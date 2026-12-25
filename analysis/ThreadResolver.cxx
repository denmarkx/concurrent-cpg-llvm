#include "analysis/ThreadResolver.h"
#include "analysis/SyncModel.h"
#include "andersen/PointsToAnalysis.h"
#include "llvm/ADT/BitVector.h"
#include "llvm/ADT/STLExtras.h"
#include "llvm/ADT/SmallPtrSet.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/ADT/SparseBitVector.h"
#include "llvm/IR/BasicBlock.h"
#include "llvm/IR/CFG.h"
#include "llvm/IR/Instructions.h"
#include "program/OperationSummary.h"
#include "util/Debug.h"
#include <deque>

ThreadResolver::ThreadResolver(const ProgramAnalysis &P, PointsToAnalysis &PTA, const OperationIndex &S, std::vector<SyncEvent> &syncEvents) :
    _p(P), _pta(PTA), _s(S), _syncEvents(syncEvents) {}

void ThreadResolver::run() {
    buildCallGraph();
    discoverMainThread();

    if (_threads.empty()) {
        WARN("No main thread!");
        return;
    }

    discover();
    computeCounts();
    makeSingleton();
    resolveStrong();

    INFO("Number of Threads: {}", _threads.size());
}

void ThreadResolver::buildCallGraph() {
    _callGraph = CallGraph(_p.getFunctions().size());

    for (const auto &[site, targets] : _pta.callTgts) {
        for (const llvm::Function *f : targets) {
            if (f->isDeclaration()) 
                continue;

            const Operation *op = _s.lookup(*f);
            _callGraph.addEdge(_p.getFunctionByInstrId(site), _p.getFuncId(f), site, op && !op->fromWrapper);
        }
    }

    for (const SpawnInfo &c : _pta.callbacks) {
        for (const llvm::Function *f : c.routines) {
            if (!f->isDeclaration())
                _callGraph.addEdge(_p.getFunctionByInstrId(c.site), _p.getFuncId(f), c.site, false);
        }
    }

    for (const SpawnInfo &o : _pta.onceCalls) {
        for (const llvm::Function *f : o.routines) {
            if (!f->isDeclaration()) {
                _callGraph.addEdge(_p.getFunctionByInstrId(o.site), _p.getFuncId(f), o.site, false);
                _onceCalls.push_back({o.site, _p.getFuncId(f)});
            }
        }
    }

    _callGraph.finish();
}

void ThreadResolver::discoverMainThread() {
    Thread main{};

    const llvm::Function *f = _p.m->getFunction("main");
    if (!f) {
        WARN("Could not find main thread.");
        return;
    }

    main.entries.push_back(_p.getFuncId(f));
    main.m = Count::One;
    main.exec.assign(_p.getFunctions().size(), Count::Zero);
    _threads.push_back(main);
}

void ThreadResolver::discover() {
    std::deque<uint32_t> work{0};

    while (!work.empty()) {
        uint32_t tId = work.front();
        work.pop_front();

        llvm::BitVector runs = _callGraph.closure(_threads[tId].entries);
        llvm::errs() << _pta.spawns.size() << "\n";

        for (uint32_t k=0; k < _pta.spawns.size(); k++) {
            const SpawnInfo &sp = _pta.spawns[k];
            if (!runs.test(_p.getFunctionByInstrId(sp.site)))
                continue;

            for (uint32_t r : routines(sp)) {
                // if a (site, routine) already exists on the path to main, we fold it into its ancestor.
                if (uint32_t a = getAncestor(tId, sp.site, r); ~a != 0u) {
                    _threads[a].recursive = true;
                    continue;
                }

                auto [it, fresh] = _byKey.try_emplace(ThreadKey{sp.site, r, tId});
                if (!fresh)
                    continue;

                uint32_t newId = _threads.size();
                it->second = newId;

                _threads.push_back(makeChild(tId, sp.site, r, k));
                _childrenAt[sp.site].push_back(newId);
                work.push_back(newId);
            }
        }
    }
}

void ThreadResolver::computeCounts() {
    bool changed = 1;
    while (changed) {
        changed = 0;

        for (Thread &t : _threads) {
            std::vector<Count> next(_p.getFunctions().size(), Count::Zero);

            for (uint32_t e : t.entries) {
                next[e] = next[e] + t.m;
            }

            for (const std::vector<uint32_t> &scc : _callGraph.sccsCallersFirst()) {
                Count in = Count::Zero;
                for (uint32_t f : scc)
                    in = in + next[f];

                if (in == Count::Zero)
                    continue; // never reached by t

                if (_callGraph.isRecursive(scc[0]))
                    for (uint32_t f : scc)
                        next[f] = Count::W;

                for (uint32_t f : scc) {
                    for (const CallEdge &e : _callGraph.edgesFrom(f)) {
                        if (e.viaPrimitive)
                            continue;

                        if (_callGraph.sccOf(e.callee) == _callGraph.sccOf(f))
                            continue;

                        next[e.callee] = next[e.callee] + (next[f] * getCycleFactor(e.site));
                    }
                }
            }

            if (next != t.exec) {
                t.exec = std::move(next);
                changed = 1;
            }
        }

        int i =0;
        for (Thread &t : _threads) {
            if (t.site == ~0u)
                continue;

            Count m = getCountInThread(t.site, _threads[t.parent]) == Count::One && !t.recursive
                ? Count::One : Count::W;

            if (m != t.m) {
                t.m = m;
                changed = 1;
            }
            i++;
        }
    }
}

void ThreadResolver::makeSingleton() {
    // A lock can be in the must set iff the analiss knows which mutex it is.
    // ..thus, we need to somehow identify stack/heap objs as these "singletons"
    // otherwise, we cannot assume that its allocation site runs at most once.
    // which yields something unsound (probably)
    for (PtsObj &obj : _pta.objs) {
        // globals belong in the global scope (obviously)
        // and functions are also technically apart of "global" scope in LLVM
        if (obj.kind == ObjectKind::GLOBAL || obj.kind == ObjectKind::FUNC) {
            obj.singleton = true;
            continue;
        }

        auto *site = llvm::dyn_cast_or_null<llvm::Instruction>(obj.site);
        uint32_t id = site ? _p.getInstrId(site) : ~0u;
        if (id == ~0u) {
            obj.singleton = false;
            continue;
        }

        Count total = Count::Zero;
        for (const Thread &t : _threads) {
            total = total + getCountInThread(id, t);
        }

        obj.singleton = getSiteCount(id, 0) == Count::One;
    }
}

llvm::SmallVector<uint32_t, 2> ThreadResolver::routines(const SpawnInfo &sp) {
    llvm::SmallVector<uint32_t, 2> out;
    for (const llvm::Function *f : sp.routines) {
        if (!f->isDeclaration())
            out.push_back(_p.getFuncId(f));
    }

    if (!out.empty())
        return out;

    for (const llvm::Function *f : _pta.escaped)
        if (!f->isDeclaration() && f->arg_size() <= 1)
            out.push_back(_p.getFuncId(f));
    return out;
}

void ThreadResolver::resolveStrong() {
    // for sync events, its important to denote if its over-approx'd or not.
    for (SyncEvent &e : _syncEvents) {
        if (e.op->conditional || e.locations.count() != 1 || !e.hasSingleCallee)
            continue;

        uint32_t loc = e.locations.find_first();
        const PtsObj &obj = _pta.objs[_pta.locs[loc].objectId];
        if (obj.singleton) {
            e.strong = true;
            e.lockLocation = loc;
        }
    }

    for (Thread &t : _threads) {
        if (t.site == ~0u)
            continue;

        for (const SyncEvent &e : _syncEvents) {
            if (e.kind == SyncKind::JOIN && mayJoin(e, t) && isFullJoin(t, e.instr)) {
                t.fullJoin = true;
                break;
            }
        }

        if (!t.fullJoin && t.m == Count::W)
            resolveJoin(t);
    }
}

Thread ThreadResolver::makeChild(uint32_t parent, uint32_t site, uint32_t routine, uint32_t k) {
    Thread t{
        uint32_t(_threads.size()), 
        site,
        parent,
        Count::One,
        false,
        false,
        {},
        {routine}
    };

    t.exec.assign(_p.getFunctions().size(), Count::Zero);

    for (const SyncEvent &e : getEventsAt(_syncEvents, site)) {
        if (e.kind == SyncKind::SPAWN) {
            t.handleLocs |= e.locations;
        }
    }
    return t;
}

llvm::SmallVector<uint32_t, 2> ThreadResolver::getThreadsExecuting(uint32_t instrId) const {
    llvm::SmallVector<uint32_t, 2> retval;

    for (const Thread &t : _threads) {
        if (t.exec[_p.getFunctionByInstrId(instrId)] != Count::Zero)
            retval.push_back(t.id);
    }

    return retval;
}

llvm::ArrayRef<Thread> ThreadResolver::getAllThreads() const {
    return _threads;
}

const CallGraph& ThreadResolver::getCallGraph() const {
    return _callGraph;
}

llvm::ArrayRef<uint32_t> ThreadResolver::getSpawnedAt(uint32_t site) const {
    auto it = _childrenAt.find(site);
    if (it == _childrenAt.end()) return {};
    return it->second;
}

llvm::SmallVector<uint32_t, 2> ThreadResolver::getJoinedAt(uint32_t join) const {
    llvm::SmallVector<uint32_t, 2> out;
    for (const SyncEvent &e : getEventsAt(_syncEvents, join)) {
        if (e.kind == SyncKind::JOIN) {
            for (const Thread &t : _threads) {
                if (t.site != ~0u && mayJoin(e, t))
                    out.push_back(t.id);
            }
        }
    }
    return out;
}

bool ThreadResolver::isAncestor(uint32_t a, uint32_t b) const {
    for (uint32_t x = _threads[b].parent; x != ~0u; x = _threads[x].parent) {
        if (x == a)
            return true;
    }
    return false;
}

/*
 * Nearest thread on path t, parent(t), ..., main at (site, routine)
*/
uint32_t ThreadResolver::getAncestor(uint32_t t, uint32_t site, uint32_t routine) const {
    for (uint32_t a = t; a != ~0u; a = _threads[a].parent) {
        if (_threads[a].site == site && _threads[a].entries[0] == routine)
            return a;
    }
    return ~0u;
}

Count ThreadResolver::getCycleFactor(int i) const {
    return _p.getBlock(_p.getBlockFromInstr(i)).inCycle ? Count::W : Count::One;
}

Count ThreadResolver::getCountInThread(int i, const Thread &t) const {
    return t.exec[_p.getFunctionByInstrId(i)] * getCycleFactor(i);
}

/*
 * Count of writers to loc plus any spawns that may write a handle there.
*/
unsigned int ThreadResolver::getWritersOf(uint32_t loc) const {
    unsigned int n=0;

    const auto &insts = _p.getInstructions();
    for (uint32_t i=0; i < insts.size() && n < 2; i++) {
        if (auto *store = llvm::dyn_cast<llvm::StoreInst>(insts[i])) {
            if (_s.lookup(*store->getFunction()))
                continue;

            uint32_t fn = _p.getFunctionByInstrId(i);
            if (llvm::none_of(_threads, [&](const Thread &t) {
                return t.exec[fn] != Count::Zero;
            })) {
                continue;
            }

            const llvm::SparseBitVector<> &p = _pta.ptsOf(store->getPointerOperand());
            if (p.test(loc) && p.count() == 1)
                n++;
            continue;
        }

        for (const SyncEvent &e : getEventsAt(_syncEvents, i)) {
            if (e.kind == SyncKind::SPAWN && (*e.op)[Role::HANDLE_OUT] && e.locations.test(loc))
                n++;
        }
    }

    return n;
}

bool ThreadResolver::isFullJoin(const Thread &t, uint32_t join) const {
    if (t.m != Count::One)
        return false;

    const SyncEvent *j = nullptr;
    for (const SyncEvent &e : getEventsAt(_syncEvents, join))
        if (e.kind == SyncKind::JOIN)
            j = &e;

    // join must read t's handle
    if (!j || j->locations != t.handleLocs || j->locations.count() != 1) {
        return false;
    }

    // join can have one location written
    if (getWritersOf(j->locations.find_first()) != 1)
        return false;

    // the join must also be in the spawn's function and post-dominates the spawn
    uint32_t f = _p.getFunctionByInstrId(join);
    if (f != _p.getFunctionByInstrId(t.site))
        return false;

    const llvm::Instruction *joinInstr = _p.getInstructions()[join];
    const llvm::Instruction *siteInstr = _p.getInstructions()[t.site];
    if (joinInstr->getParent() == siteInstr->getParent())
        return join > t.site;

    // a normal path from spawn -> a return passes some join..this sort of includes exception paths
    // unless the policy shows that unwinding cannot reach the normal code again.
    bool skipUnwind = _s.getExceptionPolicy(*siteInstr->getFunction()) != ExceptionPolicy::UNWIND;
    const llvm::BasicBlock *joinBlock = joinInstr->getParent();

    llvm::SmallPtrSet<const llvm::BasicBlock*, 32> seen;
    llvm::SmallVector<const llvm::BasicBlock*, 16> work;
    work.push_back(siteInstr->getParent());

    while (!work.empty()) {
        const llvm::BasicBlock *b = work.pop_back_val();
        if (b == joinBlock || !seen.insert(b).second)
            continue;
        
        if (llvm::isa<llvm::ReturnInst>(b->getTerminator()))
            return false;

        auto *inv = llvm::dyn_cast<llvm::InvokeInst>(b->getTerminator());
        for (const llvm::BasicBlock *n : llvm::successors(b)) {
            if (n->isLandingPad() && (skipUnwind || (inv && inv->doesNotThrow())))
                continue;
            work.push_back(n);
        }
    }

    return true;
}

uint32_t ThreadResolver::getOnceFlag(uint32_t instr, llvm::ArrayRef<SyncEvent> events) const {
    uint32_t f = _p.getFunctionByInstrId(instr);
    uint32_t flag = ~0u;

    for (const OnceCall &o : _onceCalls) {
        if (o.routine != f)
            continue;

        for (const SyncEvent &e : getEventsAt(events, o.site)) {
            if (e.kind != SyncKind::ONCE || !e.strong) {
                return ~0u;
            }
            if (flag != ~0u && flag != e.lockLocation) {
                return ~0u;
            }
            flag = e.lockLocation;
        }
    }

    // Routine must not be reachable any other way..
    for (const CallEdge &e : _callGraph.edgesInto(f)) {
        if (llvm::any_of(_onceCalls, [&](const OnceCall &o) {
            return o.site == e.site;
        }))
            continue;

        if (llvm::any_of(_threads, [&](const Thread &t) {
            return t.exec[e.caller] != Count::Zero;
        }))
            return ~0u;
    }

    for (const Thread &t : _threads) {
        if (llvm::is_contained(t.entries, f)) {
            return ~0u;
        }
    }

    return flag;
}

/*
 * How many times some instr runs over all threads..
*/
Count ThreadResolver::getSiteCount(uint32_t id, unsigned int depth) const {
    Count total = Count::Zero;
    for (const Thread &t : _threads)
        total = total + getCountInThread(id, t);

    uint32_t f = _p.getFunctionByInstrId(id);
    bool runs = llvm::any_of(_threads, [&](const Thread &t) {
        return t.exec[f] != Count::Zero;
    });

    if (runs || depth > 8)
        return runs ? total : Count::W;

    for (const CallEdge &e : _callGraph.edgesInto(f))
        total = total + getSiteCount(e.site, depth + 1);

    if (_callGraph.isRecursive(f))
        total = total == Count::Zero ? Count::Zero : Count::W;

    return total;
}

