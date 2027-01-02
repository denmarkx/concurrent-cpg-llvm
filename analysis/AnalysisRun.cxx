#include "AnalysisRun.h"
#include "analysis/AtomicCandidates.h"
#include "analysis/HeapContextClone.h"
#include "analysis/LockOrder.h"
#include "analysis/Lockset.h"
#include "analysis/MemoryModelRelations.h"
#include "analysis/SharedObjects.h"
#include "analysis/SyncModel.h"
#include "program/AtomicNormalization.h"
#include "analysis/RaceCandidates.h"
#include "program/CallGraph.h"
#include "llvm/ADT/ArrayRef.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/ADT/SparseBitVector.h"
#include "llvm/Analysis/CFG.h"
#include <memory>

AnalysisRun::AnalysisRun(llvm::Module &m) {
    _index = std::make_unique<OperationIndex>("profiles/posix");
    inlineAtomicHelpers(m, *_index);
    HeapContext::cloneAllocatingFunctions(m, *_index);

    _p = std::make_unique<ProgramAnalysis>();
    _p->index(m);

    promoteWrappers(*_index, *_p);

    _pta = std::make_unique<PointsToAnalysis>(*_p, *_index);
    _pta->run();

    _syncEvents = std::move(buildSyncEvents(*_p, *_pta, *_index));

    _threads = std::make_unique<ThreadResolver>(*_p, *_pta, *_index, _syncEvents);
    _threads->run();

    _mhp = std::make_unique<MHParallel>(*_p, *_pta, *_threads, _syncEvents);
    _mhp->run();

    _ls = std::make_unique<Lockset>(*_p, *_pta, *_threads, _syncEvents, *_index);
    _ls->run();

    _mm = std::make_unique<MemoryModel>(*_p, *_pta, *_threads, *_index, _syncEvents);
    _mm->run();

    _shared = std::move(computeSharedObjects(*_p, *_pta, _syncEvents));

    _lo = std::make_unique<LockOrder>(*_p, *_pta, *_threads, _syncEvents, *_ls, *_mhp);
    _lo->collect();

    _may = std::make_unique<MayRelations>(*_p, *_pta, *_threads, *_mm, _syncEvents, _ls->getAccesses());
    _may->run();

    _ownership = std::make_unique<Ownership>(*_p, *_pta, *_ls, *_threads, *_index);
    _ownership->run();

    populate();

    // keeping these funcs as returning a vec<Finding> for unit tests
    _races = computeRaces();
    _atomicity = computeAtomicity();
    _deadlocks = computeDeadlocks();

    classifyEvidence();
}

void AnalysisRun::populate() {
    _unmodeled.resize(_pta->objs.size());

    for (const Access &acc : _ls->getAccesses().all())
        _accessAt.try_emplace(acc.instr, &acc);

    llvm::SmallVector<uint32_t, 32> work;
    auto reach = [&](const llvm::SparseBitVector<> &pts) {
        for (uint32_t loc : pts) {
            uint32_t o = _pta->locs[loc].objectId;
            if (_pta->objs[o].kind == ObjectKind::UNIVERSAL || _unmodeled.test(o))
                continue;
            _unmodeled.set(o);
            work.push_back(o);
        }
    };

    for (uint32_t i : _pta->unknownCalls) {
        const auto *cs = llvm::dyn_cast<llvm::CallBase>(_p->getInstructions()[i]);
        if (!cs)
            continue;
        for (const llvm::Use &a : cs->args()) {
            if (a->getType()->isPointerTy())
                reach(_pta->ptsOf(a.get()));
        }
    }

    // ..there may still be something left in the wl
    while (!work.empty()) {
        uint32_t o = work.pop_back_val();
        for (const auto &f : _pta->objs[o].fields)
            reach(_pta->contentsOf(f.second));
    }
}

std::vector<Finding> AnalysisRun::computeRaces() const {
    std::vector<Finding> out;

    auto candidates = findRaces(*_p, *_pta, _ls->getAccesses(), *_mm, *_mhp, _shared, _threads.get(), _ownership.get());
    for (size_t i=0; i < candidates.size(); i++) {
        const RaceCandidate &r = candidates[i];
        Finding f{FindingType::RACE, i};

        f.flags = accessFlags(r.a, r.b, r.objId, r.accA, r.accB);
        f.ffi = acrossBoundary({r.a, r.b});
        f.object = r.objId;
        f.accesses.push_back(getWitness(r.a, AccessRole::FIRST, r.accA));
        f.accesses.push_back(getWitness(r.b, AccessRole::SECOND, r.accB));
        addCrossings(f);

        std::string pa = position(r.a);
        std::string pb = position(r.b);
        f.where = pa < pb ? pa + " <-> " + pb : pb + " <-> " + pa;
        out.push_back(std::move(f));
    }

    return out;
}

std::vector<Finding> AnalysisRun::computeAtomicity() const {
    std::vector<Finding> out;

    auto candidates = findViolations(*_p, *_pta, _ls->getAccesses(),
        *_mm, _syncEvents, *_mhp, _shared, _ownership.get());

    for (size_t i=0; i < candidates.size(); i++) {
        const AtomicCandidate &a = candidates[i];
        Finding f{FindingType::ATOMICITY, i};

        uint32_t obj = ~0u;
        if (const Access *acc = _accessAt.lookup(a.first); acc && acc->locations.count())
            obj = _pta->locs[acc->locations.find_first()].objectId;

        f.flags = (accessFlags(a.first, a.other, obj) | accessFlags(a.second, a.other, obj)) & ~MAY_LOCKED; 
        f.where = position(a.first) + " .. " + position(a.second) + " / " + position(a.other);
        f.ffi = acrossBoundary({a.first, a.second, a.other});
        f.object = obj;
        f.accesses.push_back(getWitness(a.first, AccessRole::FIRST));
        f.accesses.push_back(getWitness(a.second, AccessRole::SECOND));
        f.accesses.push_back(getWitness(a.other, AccessRole::REMOTE));
        addCrossings(f);

        llvm::SparseBitVector<> common = _ls->getMayAt(a.first);
        common &= _ls->getMayAt(a.second);
        for (uint32_t l : common) {
            uint32_t base = l & ~sharedBit;
            if (a.released.test(base))
                continue;

            const auto &mo = _ls->getMayAt(a.other);
            if (mo.test(base) || (!(l & sharedBit) && mo.test(base | sharedBit))) {
                f.flags |= MAY_LOCKED;
                break;
            }
        }

        out.push_back(std::move(f));
    }
    return out;
}

std::vector<Finding> AnalysisRun::computeDeadlocks() const {
    std::vector<Finding> out;

    auto cycles = _lo->getDistinctCycles(_lo->cycles());
    llvm::errs() << cycles.size() << "\n";
    llvm::errs() << _lo->cycles().size() << "\n";
    llvm::errs() << _lo->selfDeadlocks().size() << "\n";
    for (uint32_t k=0; k < cycles.size(); k++) {
        const LockCycle &c = cycles[k].first;
        Finding f{FindingType::DEADLOCK, k};

        std::string where = "";
        llvm::SmallVector<uint32_t, 4> at;
        for (uint32_t e : c.edges) {
            const LockEdge &edge = _lo->edges()[e];
            if (!edge.mustHeld.test(edge.from))
                f.flags |= MAY_HELD;
            for (uint32_t l : {edge.from, edge.to}) {
                if (!_pta->objs[_pta->locs[l].objectId].singleton)
                    f.flags |= SUMMARY_OBJ;
            }
            where += (where.empty() ? "" : " -> ") + position(edge.via);
            at.push_back(edge.via);
            f.lockEdges.push_back(e);

            uint32_t s = f.lockEdges.size()-1;
            uint32_t held = heldAcquire(edge.from, edge.at, edge.via, edge.thread);
            if (held != ~0u)
                f.accesses.push_back(lockWitness(held, AccessRole::HELD, s, edge.from, edge.thread));
            f.accesses.push_back(lockWitness(edge.at, AccessRole::TAKES, s, edge.to, edge.thread));
        }

        f.cycles = cycles[k].second;
        f.ffi = acrossBoundary(at);
        f.where = std::to_string(c.edges.size()) + ": " + where;

        addCrossings(f);
        out.push_back(std::move(f));
    }

    // re-entrant locks 
    for (const SelfDeadlock &d : _lo->selfDeadlocks()) {
        Finding f{FindingType::DEADLOCK, out.size()};
        f.form = DeadlockType::RELOCK;
        uint32_t lock = d.lock;
        if (!_pta->objs[_pta->locs[lock].objectId].singleton)
            f.flags |= SUMMARY_OBJ;

        uint32_t held = heldAcquire(lock, d.at, ~0u, d.thread);
        if (held != ~0u)
            f.accesses.push_back(lockWitness(held, AccessRole::HELD, 0, lock, d.thread));
        f.accesses.push_back(lockWitness(d.at, AccessRole::TAKES, 0, lock, d.thread));
        
        f.ffi = acrossBoundary({held, d.at});
        f.where = "1: " + (held != ~0u ? position(held) + " -> " : "") + position(d.at);

        addCrossings(f);
        out.push_back(std::move(f));
    }

    return out;
}

unsigned int AnalysisRun::accessFlags(uint32_t a, uint32_t b, uint32_t obj, uint32_t accA, uint32_t accB) const {
    unsigned int flags = 0;
    const Access *x = accA != ~0u ? &_ls->getAccesses()[accA] : _accessAt.lookup(a);
    const Access *y = accB != ~0u ? &_ls->getAccesses()[accB] : _accessAt.lookup(b);

    if ((x && x->locations.count() > 1) || (y && y->locations.count() > 1))
        flags |= MAY_ALIAS;
    if (obj < _pta->objs.size() && !_pta->objs[obj].singleton)
        flags |= SUMMARY_OBJ;
    if (obj < _unmodeled.size() && _unmodeled.test(obj))
        flags |= UNMODELED;

    const auto &ma = _ls->getMayAt(a);
    const auto &mb = _ls->getMayAt(b);
    for (uint32_t l : ma) {
        uint32_t base = l & ~sharedBit;
        if (mb.test(base) || (!(l & sharedBit) && mb.test(base | sharedBit))) {
            flags |= MAY_LOCKED;
            break;
        }
    }

    return flags;
}

bool AnalysisRun::acrossBoundary(llvm::ArrayRef<uint32_t> instrs) const {
    llvm::SmallVector<Language, 4> langs;
    auto add = [&](const llvm::Function *f) {
        Language lang = _index->getLanguage(*f);
        if (!llvm::is_contained(langs, lang))
            langs.push_back(lang);
    };

    for (uint32_t instr : instrs) {
        if (instr == ~0u)
            continue;

        add(_p->getInstructions()[instr]->getFunction());

        // then for the rest of the threads:
        for (uint32_t t : _threads->getThreadsExecuting(instr)) {
            for (uint32_t entry : _threads->getAllThreads()[t].entries)
                add(_p->getFunctions()[entry].f);
        }
    }

    return langs.size() > 1;
}

WitnessAccess AnalysisRun::getWitness(uint32_t instr, AccessRole role, uint32_t accIdx) const {
    WitnessAccess w{instr, role};
    
    const Access *acc = accIdx != ~0u ? &_ls->getAccesses()[accIdx] : _accessAt.lookup(instr);
    if (acc) {
        w.isWrite = acc->isWrite;
        w.atomic = acc->atomic;
        for (uint32_t l : acc->locations)
            w.locations.push_back(l);
    }

    for (uint32_t t : _threads->getThreadsExecuting(instr))
        w.threads.push_back(t);

    w.locks = heldLocks(instr);
    return w;
}

llvm::SmallVector<HeldLock, 2> AnalysisRun::heldLocks(uint32_t instr) const {
    llvm::SmallVector<HeldLock, 2> held;

    const auto &must = _ls->getMustAt(instr);
    for (uint32_t l : _ls->getMayAt(instr))
        held.push_back({l & ~sharedBit, (l & sharedBit) != 0, must.test(l)});
    return held;
}

WitnessAccess AnalysisRun::lockWitness(uint32_t instr, AccessRole role, uint32_t step, uint32_t lock, uint32_t thread) const {
    WitnessAccess w{instr, role};
    w.step = step;

    if (thread != ~0u)
        w.threads.push_back(thread);
    w.locations.push_back(lock);
    w.locks = heldLocks(instr);
    return w;
}

/*
 * LockOrder records which lock is held when another is taken..but not the instr that took it..
 * since this is only needed for the witness, we can put that here
 *
 * the next problem is that several acquires can qualify, so the match is determined in the order of
 *  a. one that dominates at
 *  b. one that reaches at
 *. c. one that dominates via
 *  d. one that reaches via
 *  e. any acquire the thread runs
 *  f. at
 *  or ~0u if undeterminable.
*/
uint32_t AnalysisRun::heldAcquire(uint32_t lock, uint32_t at, uint32_t via, uint32_t thread) const {
    const auto &instrs = _p->getInstructions();

    // acquire candidates
    llvm::SmallVector<uint32_t, 4> acquires;
    bool atAcquires = false;
    for (const SyncEvent &e : _syncEvents)
        if ((e.kind == SyncKind::LOCK || e.kind == SyncKind::RDLOCK || e.kind == SyncKind::TRYLOCK) &&
            e.locations.test(lock)) {
            if (e.instr == at) atAcquires = true;
            else acquires.push_back(e.instr);
        }

    auto first = [&](auto test) {
        for (uint32_t a : acquires)
            if (test(a)) return a;
        return ~0u;
    };

    // handler for tests a-d:
    for (uint32_t target : {at, via}) {
        if (target == ~0u) 
            continue;

        uint32_t f = _p->getFunctionByInstrId(target);
        const llvm::DominatorTree &dt = _p->getDomTree(f);
        
        auto here = [&](uint32_t a) {
            return a != target && _p->getFunctionByInstrId(a) == f;
        };

        if (uint32_t a = first([&](uint32_t a) { 
            return here(a) && dt.dominates(instrs[a], instrs[target]); 
        }); a != ~0u)
            return a;

        if (uint32_t a = first([&](uint32_t a) {
            return here(a) && llvm::isPotentiallyReachable(instrs[a], instrs[target], nullptr, &dt);
        }); a != ~0u)
            return a;
    }

    // acqs of the lock this thread runs
    if (uint32_t a = first([&](uint32_t a) {
        return llvm::is_contained(_threads->getThreadsExecuting(a), thread);
    }); a != ~0u)
        return a;

    // f.
    return atAcquires ? at : ~0u;
}

/*
 * FFI crossing on shortest chain of calls from thread's entry to access func,
 * calls on it and the spawn.
*/
void AnalysisRun::addCrossings(Finding &f) const {
    if (!f.ffi)
        return;

    const CallGraph &cg = _threads->getCallGraph();
    const auto &funcs = _p->getFunctions();

    llvm::DenseSet<uint32_t> spawns;
    for (const SyncEvent &e : _syncEvents) {
        if (e.kind == SyncKind::SPAWN)
            spawns.insert(e.instr);
    }

    for (WitnessAccess &w : f.accesses) {
        uint32_t tgt = _p->getFunctionByInstrId(w.instr);
        for (uint32_t t : w.threads) {
            const Thread &th = _threads->getAllThreads()[t];

            // discover call edges each func was reached by on the way back from tgt.
            llvm::DenseMap<uint32_t, const CallEdge*> towards;
            towards.insert({tgt, nullptr});

            std::vector<uint32_t> work{tgt};
            uint32_t entry = ~0u;

            for (size_t q=0; q < work.size() && entry == ~0u; q++) {
                if (llvm::is_contained(th.entries, work[q])) {
                    entry = work[q];
                    break;
                }

                for (const CallEdge &e : cg.edgesInto(work[q])) {
                    if (!spawns.count(e.site) && towards.try_emplace(e.caller, &e).second)
                        work.push_back(e.caller);
                }
            }

            if (entry == ~0u)
                continue;

            auto cross = [&](uint32_t site, uint32_t from, uint32_t to, bool spawn) {
                const llvm::Function &x = *funcs[from].f;
                const llvm::Function &y = *funcs[to].f;
                if (crossesLanguage(x, y))
                    w.crossings.push_back({
                        site,
                        _index->getLanguage(x),
                        _index->getLanguage(y),
                        spawn, t
                    });
            };

            // chain
            for (const CallEdge *e = towards.lookup(entry); e; e = towards.lookup(e->callee))
                cross(e->site, e->caller, e->callee, false);

            // spawn sites
            if (th.site != ~0u)
                cross(th.site, _p->getFunctionByInstrId(th.site), entry, true);
        }
    }
}

bool AnalysisRun::crossesLanguage(const llvm::Function &caller, const llvm::Function &callee) const {
    Language a = _index->getLanguage(caller);
    Language b = _index->getLanguage(callee);

    if (a == b || a == Language::UNKNOWN || b == Language::UNKNOWN)
        return false;

    if (!callee.isDeclaration())
        return true;

    return !_index->lookup(callee) &&
        !_index->isAllocator(callee) &&
        !_index->isPure(callee) &&
        !callee.isIntrinsic();
}
