#include "MemoryModel.h"
#include "analysis/SyncModel.h"
#include "analysis/ThreadResolver.h"
#include "andersen/PointsToAnalysis.h"
#include "program/CallGraph.h"
#include "program/OperationSummary.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/ADT/SparseBitVector.h"
#include "llvm/IR/Dominators.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/LLVMContext.h"
#include "llvm/Support/AtomicOrdering.h"
#include <optional>
#include <utility>
#include "analysis/MemoryModelUtil.h"
#include "util/Debug.h"

MemoryModel::MemoryModel(const ProgramAnalysis &P, PointsToAnalysis &PTA, const ThreadResolver &TR, const OperationIndex &S,
    const std::vector<SyncEvent> &syncEvents) :
    _p(P),
    _pta(PTA),
    _tr(TR),
    _s(S),
    _syncWith(TR.getAllThreads().size()),
    _syncEvents(syncEvents),
    _startEvents(TR.getAllThreads().size(), ~0u),
    _exitEvents(TR.getAllThreads().size(), ~0u),
    _firstInstrAt(P.getInstructions().size(), ~0u)
{}

void MemoryModel::run() {
    identifyEvents();
    buildProgramOrder();
    buildSynchronizesWith();
}

void MemoryModel::identifyEvents() {
    for (uint32_t i=0; i < _p.getInstructions().size(); i++) {
        const llvm::Instruction *instr = _p.getInstructions()[i];

        auto threads = _tr.getThreadsExecuting(i);
        if (threads.empty())
            continue;

        MemoryEvent event;
        event.instr = i;
        event.threads = threads;

        if (auto *load = llvm::dyn_cast<llvm::LoadInst>(instr)) {
            event.kind = EventKind::READ;
            event.rMode = load->getOrdering();
            event.rMustMode = load->getOrdering();
            event.locations = getAccessLocations(load->getPointerOperand(), load->getType());
        }

        else if(auto *store = llvm::dyn_cast<llvm::StoreInst>(instr)) {
            event.kind = EventKind::WRITE;
            event.wMode = store->getOrdering();
            event.locations = getAccessLocations(store->getPointerOperand(), store->getValueOperand()->getType());

            // This is mostly useful for atomics rather than actual store instructinos.
            if (auto *c = llvm::dyn_cast<llvm::ConstantInt>(store->getValueOperand()); c && c->getBitWidth() <= 64)
                event.constVal = c->getSExtValue();
        }

        else if (auto *rmw = llvm::dyn_cast<llvm::AtomicRMWInst>(instr)) {
            event.kind = EventKind::RMW;
            event.rMode = rmw->getOrdering();
            event.rMustMode = rmw->getOrdering();
            event.wMode = rmw->getOrdering();
            event.locations = getAccessLocations(rmw->getPointerOperand(), rmw->getType());
        }

        else if (auto *cxhg = llvm::dyn_cast<llvm::AtomicCmpXchgInst>(instr)) {
            event.kind = EventKind::RMW;
            AtomicOrdering succ = cxhg->getSuccessOrdering();
            if (cxhg->getSuccessOrdering() == AtomicOrdering::Release)
                succ = AtomicOrdering::Monotonic;
            if (cxhg->getSuccessOrdering() == AtomicOrdering::AcquireRelease)
                succ = AtomicOrdering::Acquire;

            AtomicOrdering fail = cxhg->getFailureOrdering();
            bool acqS = isAtLeastOrStrongerThan(succ, AtomicOrdering::Acquire);
            bool acqF = isAtLeastOrStrongerThan(fail, AtomicOrdering::Acquire);

            event.rMode = (acqS || acqF) ? AtomicOrdering::Acquire : AtomicOrdering::Monotonic;
            event.rMustMode = (acqS && acqF) ? AtomicOrdering::Acquire : AtomicOrdering::Monotonic;
            event.wMode = cxhg->getSuccessOrdering();
            event.locations = getAccessLocations(cxhg->getPointerOperand(), cxhg->getCompareOperand()->getType());
        }

        else if (auto *fence = llvm::dyn_cast<llvm::FenceInst>(instr)) {
            if (fence->getSyncScopeID() != llvm::SyncScope::System)
                continue;
            event.kind = EventKind::FENCE;
            event.rMode = fence->getOrdering();
            event.rMustMode = fence->getOrdering();
            event.wMode = fence->getOrdering();
        }

        else if (auto syncEvent = getEventsAt(_syncEvents, i); !syncEvent.empty()) {
            addSyncEvents(std::move(event), syncEvent);
            continue;
        } else {
            continue;
        }

        add(std::move(event));
    }

    for (const Thread &t : _tr.getAllThreads()) {
        MemoryEvent startE;
        startE.kind = EventKind::START;
        startE.threads = {t.id};
        _startEvents[t.id] = add(std::move(startE));

        MemoryEvent exitE;
        exitE.kind = EventKind::EXIT;
        exitE.threads = {t.id};
        _exitEvents[t.id] = add(std::move(exitE));
    }

    for (uint32_t l : getAtomicLocations()) {
        MemoryEvent e;
        e.kind = EventKind::INIT;
        e.locations.set(l);
        e.constVal = Util::getInitializerValue(_pta, l);
        _initEvents[l] = add(std::move(e));
    }
}

uint32_t MemoryModel::add(MemoryEvent e) {
    e.id = _events.size();

    if (e.instr != ~0u && _firstInstrAt[e.instr] == ~0u)
        _firstInstrAt[e.instr] = e.id;

    if (e.kind == EventKind::WRITE || e.kind == EventKind::RMW)
        for (uint32_t l : e.locations)
            _writers[l].push_back(e.id);
    
    if (e.kind == EventKind::READ || e.kind == EventKind::RMW)
        for (uint32_t l : e.locations)
            _readers[l].push_back(e.id);

    DEBUG("New Event: {}", e.format());
    _events.push_back(std::move(e));
    return _events.back().id;
}

void MemoryModel::addSyncEvents(MemoryEvent e, llvm::ArrayRef<SyncEvent> events) {
    for (const SyncEvent &s : events) {
        MemoryEvent lib = e;
        lib.kind = EventKind::LIB;

        // TODO: atomics

        _syncOf[&s] = add(std::move(lib));
    }
}

/*
 * Returns locations of the object that reside in [offset, offset + size).
*/
llvm::SparseBitVector<> MemoryModel::getAccessLocations(const llvm::Value *ptr, llvm::Type *ty) const {
    uint64_t size = _p.m->getDataLayout().getTypeStoreSize(ty);

    llvm::SparseBitVector<> retval;
    for (uint32_t loc : _pta.ptsOf(ptr)) {
        const PtsObj &obj = _pta.objs[_pta.locs[loc].objectId];

        uint64_t low = _pta.locs[loc].offset;

        for (auto it = obj.fields.lower_bound(low); it != obj.fields.end() && it->first < low + size; it++) {
            retval.set(it->second);
        }
    }

    return retval;
}

llvm::SmallVector<std::pair<uint32_t, bool>, 4> MemoryModel::getNextEvents(uint32_t tId, llvm::ArrayRef<uint32_t> starts) const {
    llvm::SmallVector<std::pair<uint32_t, bool>, 4> out;
    llvm::SmallVector<std::pair<uint32_t, bool>, 8> stack;

    for (uint32_t s : starts)
        stack.push_back({s, false});

    llvm::DenseSet<std::pair<uint32_t, unsigned int>> seen;
    while (!stack.empty()) {
        auto [i, back] = stack.pop_back_val();

        if (!seen.insert({i, unsigned(back)}).second)
            continue;

        if (uint32_t f = _firstInstrAt[i]; f != ~0u) {
            for (; f < _events.size() && _events[f].instr == i; f++)
                out.push_back({f, back});
            continue;
        }

        if (llvm::isa<llvm::ReturnInst>(_p.getInstructions()[i]) &&
            llvm::is_contained(_tr.getAllThreads()[tId].entries, _p.getFunctionByInstrId(i))) {
            out.push_back({_exitEvents[tId], back});
        }

        forICFGSuccessors(_p, _tr, _tr.getAllThreads()[tId], i, [&](uint32_t n) {
            stack.push_back({n, back || _p.isDomBackEdge(i, n)});
        });
    }

    return out;
}

void MemoryModel::addEdge(MemoryEdge e) {
    if (!_seenEdges.insert({e.from, e.to, e.rel, e.fromThread, e.toThread}).second)
        return;

    if (e.rel == Relations::PO) {
        _programOrder[e.from].push_back(e.to);
    } else if (e.rel == Relations::SW) {
        for (uint32_t t : _events[e.from].threads)
            if (e.fromThread == ~0u || e.fromThread == t)
                _syncWith[t].push_back(_edges.size());
    }

    DEBUG("Edge: {}", e.format());
    _edges.push_back(e);
}

void MemoryModel::buildProgramOrder() {
    _programOrder.assign(_events.size(), {});

    for (const MemoryEvent &e : _events) {
        if (e.instr == ~0u)
            continue;

        for (uint32_t t : e.threads) {
            llvm::SmallVector<uint32_t, 4> successors;
            forICFGSuccessors(_p, _tr,_tr.getAllThreads()[t], e.instr, [&](uint32_t n) {
                successors.push_back(n);
            });

            for (auto [f, back] : getNextEvents(t, successors))
                addEdge({e.id, f, Relations::PO});
        }
    }

    // start(t) -> first
    for (const Thread &t : _tr.getAllThreads()) {
        llvm::SmallVector<uint32_t, 2> entry;

        for (uint32_t f : t.entries)
            entry.push_back(_p.getFunctions()[f].startInstr);

        for (auto [f, back] : getNextEvents(t.id, entry))
            addEdge({_startEvents[t.id], f, Relations::PO});
    }
}

void MemoryModel::buildSynchronizesWith() {
    for (const SyncEvent &s : _syncEvents) {
        if (s.kind == SyncKind::SPAWN) {
            uint32_t evt = getEventOf(&s);
            for (uint32_t t : _tr.getSpawnedAt(s.instr)) {
                if (evt == ~0u)
                    break;
                DEBUG("buildSynchronizesWith: new spawn edge.");
                addEdge({_syncOf.lookup(&s), _startEvents[t], Relations::SW});
            }
        }

        if (s.kind == SyncKind::JOIN) {
            uint32_t evt = getEventOf(&s);
            for (uint32_t t : _tr.getJoinedAt(s.instr)) {
                if (evt != ~0u && _tr.getAllThreads()[t].fullJoin) {
                    DEBUG("buildSynchronizesWith: new join edge.");
                    addEdge({_exitEvents[t], evt, Relations::SW});
                }
            }
        }
    }

    for (uint32_t loc : getAtomicLocations()) {
        if (std::optional<AtomicFlag> flag = matchAtomicFlag(loc)) {
            for (uint32_t r : flag->guardedRs) {
                addEdge({flag->releaseEvt, r, Relations::SW});
            }
        }
    }

    buildSemaphoreEdges();
    buildBarrierEdges();
    buildOnceEdges();
}

/*
 * From a semaphore post, identify a wait after that post such that
 * post->wait for every wait on the semaphore.
*/
void MemoryModel::buildSemaphoreEdges() {
    llvm::SparseBitVector<> semaphores;
    for (const SyncEvent &e : _syncEvents)
        if (e.kind == SyncKind::SEM_POST && e.strong)
            semaphores.set(e.lockLocation);

    for (uint32_t l : semaphores) {
        if (getInitValue(SyncKind::SEM_INIT, l) != 0)
            continue;

        const SyncEvent *post = nullptr;
        bool valid = true;

        for (const SyncEvent &e : _syncEvents) {
            if ((e.kind != SyncKind::SEM_POST && e.kind != SyncKind::SEM_WAIT) || !e.locations.test(l))
                continue;
            if (!e.strong) {
                valid = false;
                break;
            }
            if (e.kind == SyncKind::SEM_POST) {
                if (post) {
                    // I suppose it would be right to check if there are 2 post sites
                    valid = false;
                    break;
                }
                post = &e;
            }
        }

        if (!valid || !post)
            continue;

        // the post must happen once
        uint32_t pe = getEventOf(post);
        if (pe == ~0u || _events[pe].threads.size() != 1)
            continue;

        const Thread &pt = _tr.getAllThreads()[_events[pe].threads[0]];
        if (pt.m != Count::One || _tr.getCountInThread(post->instr, pt) != Count::One)
            continue;

        for (const SyncEvent &w : _syncEvents) {
            uint32_t ext = getEventOf(&w);
            if (w.kind == SyncKind::SEM_WAIT && w.locations.test(l) && ext != ~0u)
                for (uint32_t tw : _events[ext].threads)
                    addEdge({pe, ext, Relations::SW, ~0u, tw});
        }
    }
}

/*
 * Every participant arries before any leaves, this A -> departure in B.
*/
void MemoryModel::buildBarrierEdges() {
    llvm::SparseBitVector<> barriers;
    for (const SyncEvent &e : _syncEvents)
        if (e.kind == SyncKind::BARRIER_WAIT && e.strong)
            barriers.set(e.lockLocation);

    for (uint32_t l : barriers) {
        std::optional<int64_t> n = getInitValue(SyncKind::BARRIER_INIT, l);
        if (!n)
            continue;

        llvm::SmallVector<std::pair<uint32_t, uint32_t>, 8> arrivals;
        bool valid = true;

        for (const SyncEvent &e : _syncEvents) {
            if (e.kind != SyncKind::BARRIER_WAIT || !e.locations.test(l))
                continue;
            if (!e.strong) {
                valid = false;
                break;
            }

            uint32_t evt = getEventOf(&e);
            if (evt == ~0u)
                continue;

            for (uint32_t t : _events[evt].threads) {
                const Thread &thread = _tr.getAllThreads()[t];
                if (thread.m != Count::One || _tr.getCountInThread(e.instr, thread) != Count::One) {
                    valid = false;
                    break;
                }
                arrivals.push_back({evt, t});
            }
        }

        if (!valid || int64_t(arrivals.size()) != *n)
            continue;

        for (auto [ea, ta] : arrivals) {
            for (auto [eb, tb] : arrivals) {
                if (ta != tb)
                    addEdge({ea, eb, Relations::SW, ta, tb});
            }
        }
    }
}

/*
 * For every instruction inside the init routine (I)
 * there exists I -> to every strong once call on the same flag.
*/
void MemoryModel::buildOnceEdges() {
    for (const MemoryEvent &a : _events) {
        if (a.instr == ~0u || a.threads.empty())
            continue;

        uint32_t flag = _tr.getOnceFlag(a.instr, _syncEvents);
        if (flag == ~0u)
            continue;

        for (const SyncEvent &o : _syncEvents) {
            uint32_t evt = getEventOf(&o);
            if (evt != ~0u && o.kind == SyncKind::ONCE && o.strong && o.lockLocation == flag) {
                for (uint32_t ta : a.threads) {
                    for (uint32_t to : _events[evt].threads) {
                        addEdge({a.id, evt, Relations::SW, ta, to});
                    }
                }
            }
        }
    }
}

std::vector<uint32_t> MemoryModel::getAtomicLocations() const {
    llvm::SparseBitVector<> pts;

    for (const MemoryEvent &e : _events) {
        if (e.kind != EventKind::READ &&
            e.kind != EventKind::WRITE &&
            e.kind != EventKind::RMW)
            continue;
        if (e.rMode == AtomicOrdering::NotAtomic && e.wMode == AtomicOrdering::NotAtomic)
            continue;
        pts |= e.locations;
    }

    std::vector<uint32_t> out;
    for (uint32_t loc : pts)
        out.push_back(loc);
    return out;
}

/*
 * A pair of accesses is connected by an edge a -> b if all conditions hold.
 * The name here is a bit misleading..as I sort of conflate spawn/join with rel/acq semantics.
*/
std::optional<AtomicFlag> MemoryModel::matchAtomicFlag(uint32_t l) {
    const PtsObj &obj = _pta.objs[_pta.locs[l].objectId];
    if (obj.kind == ObjectKind::UNIVERSAL || !obj.singleton)
        return std::nullopt;

    auto it = _initEvents.find(l);
    if (it == _initEvents.end()) {
        return std::nullopt;
    }

    std::optional<int64_t> initV = _events[it->second].constVal;
    if (!initV) {
        return std::nullopt;
    }

    // a: every write event on loc l has a cosnt val.
    llvm::SmallVector<uint32_t, 2> setters;

    auto wIt = _writers.find(l);
    if (wIt == _writers.end()) {
        return std::nullopt;
    }

    for (uint32_t w : wIt->second) {
        const MemoryEvent &we = _events[w];
        if (we.kind == EventKind::INIT)
            continue;
        if (we.kind == EventKind::RMW || we.locations.count() != 1 || !we.constVal) {
            return std::nullopt;
        }
        if (*we.constVal != *initV)
            setters.push_back(w);
    }

    // b. store constants minus initV are on value stored on one event.
    if (setters.size() != 1) {
        return std::nullopt;
    }

    uint32_t s = setters[0];
    uint32_t rel = getReleaseFor(s);
    if (rel == ~0u) {
        return std::nullopt;
    }

    // s must be executed by one thread that has one instance.
    const MemoryEvent &e = _events[s];
    if (e.threads.size() != 1)
        return std::nullopt;

    const Thread &t = _tr.getAllThreads()[e.threads[0]];
    if (t.m != Count::One)
        return std::nullopt;

    if (_tr.getCountInThread(e.instr, t) != Count::One)
        return std::nullopt;

    AtomicFlag flag{rel, *_events[s].constVal, {}};
    auto rIt = _readers.find(l);
    if (rIt == _readers.end())
        return flag;

    for (uint32_t r : rIt->second) {
        std::optional<GuardEdge> guard = guardsOnEqual(r, flag.value, *initV);
        if (!guard)
            continue;

        uint32_t acq = getAcquireFor(r, *guard);
        if (acq == ~0u)
            continue;

        flag.guardedRs.push_back(acq);
        _flagGuard[acq] = *guard;
    }

    return flag;
}

/*
 * Returns the instruction id for the fence dominated by all others or the one that dominates all others or ~0u.
*/
template<class T>
static uint32_t getNearestFence(const ProgramAnalysis &p, const std::vector<MemoryEvent>& events,
    const std::vector<uint32_t>& firstInstrAt, uint32_t f, T t, bool latest) {

    const llvm::DominatorTree &tree = p.getDomTree(f);
    uint32_t best = ~0u;

    for (uint32_t i=p.getFunctions()[f].startInstr; i < p.getFunctions()[f].endInstr; i++) {
        uint32_t x = firstInstrAt[i];

        if (x == ~0u || events[x].kind != EventKind::FENCE || !t(x))
            continue;

        const llvm::Instruction *instr = p.getInstructions()[i];
        const llvm::Instruction *bestInstr = best == ~0u ?
            nullptr : p.getInstructions()[events[best].instr];

        if (!bestInstr || (latest ? tree.dominates(bestInstr, instr) : tree.dominates(instr, bestInstr)))
            best = x;
    }

    return best;
}

/*
 * Returns the event that releases for the atomic write.
 * This'll return the atomic operation itself it is release
 * ..otherwise we look to the nearest dominating fence if available.
*/
uint32_t MemoryModel::getReleaseFor(uint32_t s) const {
    const MemoryEvent &e = _events[s];

    if (e.instr == ~0u || e.wMode == AtomicOrdering::NotAtomic)
        return ~0u;

    if (isAtLeastOrStrongerThan(e.wMode, AtomicOrdering::Release))
        return s;

    const llvm::Instruction *sInstr = _p.getInstructions()[e.instr];
    uint32_t f = _p.getFunctionByInstrId(e.instr);
    return getNearestFence(_p, _events, _firstInstrAt, f, [&](uint32_t x) {
        return isAtLeastOrStrongerThan(_events[x].wMode, AtomicOrdering::Release) &&
            _p.getDomTree(f).dominates(_p.getInstructions()[_events[x].instr], sInstr);
    }, true);
}

/*
 * The ev that acquires for the flag r, r itself if both outcomes of r acquire.
 * otherwise..the acq fence the guard edge leads first.
*/
uint32_t MemoryModel::getAcquireFor(uint32_t r, const GuardEdge &g) const {
    const MemoryEvent &e = _events[r];
    if (isAtLeastOrStrongerThan(e.rMustMode, AtomicOrdering::Acquire))
        return r;

    uint32_t f = _p.getFunctionByInstrId(e.instr);
    const llvm::DominatorTree &dt = _p.getDomTree(f);
    llvm::BasicBlockEdge edge(g.first, g.second);

    return getNearestFence(_p, _events, _firstInstrAt, f, [&](uint32_t x) {
        return isAtLeastOrStrongerThan(_events[x].rMode, AtomicOrdering::Acquire) && 
            dt.dominates(edge, _p.getInstructions()[_events[x].instr]->getParent());
    }, false);
}

/*
 * a precedes b on thread t.
*/
bool MemoryModel::happensBefore(uint32_t a, uint32_t b, uint32_t t) const {
    if (_events[a].kind == EventKind::START || _events[b].kind == EventKind::EXIT) return true;
    if (_events[a].kind == EventKind::EXIT || _events[b].kind == EventKind::START) return false;
    return !reachableFrom(t, _events[b].instr).test(_events[a].instr);
}

/*
 * a precedes b on thread t.
*/
bool MemoryModel::happensAfter(uint32_t a, uint32_t b, uint32_t t) const {
    if (_events[a].kind == EventKind::START) return true;

    if (_events[a].instr == ~0u || _events[b].instr == ~0u)
        return false;

    // A flag read has a SW only when it reads some value AND the instr "b" must be behind a guard.
    if (auto g = _flagGuard.find(a); g != _flagGuard.end()) {
        if (!checkGuardDominates(t, g->second, _events[b].instr, 8))
            return false;
    }

    return dominatesInThread(t, _p.getFunctionByInstrId(_events[a].instr), 
        _events[a].instr, _events[b].instr, 8); // XXX: depth 8 for now
}

/*
 * Determines if every path of threat t -> instrB passes a point in a function.
 * instrA must dominate instrB inside the func. Outside the func, instrA must dominate
 * every call site through which the thread enters instrB's function.
 * This is REALLY dependent on how optimizes the dom tree and call graph are.
*/
bool MemoryModel::dominatesInThread(uint32_t t, uint32_t f, uint32_t instrA, uint32_t instrB, unsigned int depth) const {
    uint32_t funcB = _p.getFunctionByInstrId(instrB);
    if (funcB == f)
        return _p.getDomTree(f).dominates(_p.getInstructions()[instrA], _p.getInstructions()[instrB]);

    if (depth == 0 || llvm::is_contained(_tr.getAllThreads()[t].entries, funcB))
        return false;

    bool any = false;
    for (const CallEdge &e : _tr.getCallGraph().edgesInto(funcB)) {
        if (e.viaPrimitive || _tr.getAllThreads()[t].exec[e.caller] == Count::Zero)
            continue;

        // recursively go down to check if the cs is dominated by instrA
        if (!dominatesInThread(t, f, instrA, e.site, depth-1))
            return false;
        any = true;
    }
    return any;
}

const llvm::SparseBitVector<>& MemoryModel::reachableFrom(uint32_t t, uint32_t s) const {
    auto [it, fresh] = _reachCache.try_emplace({t, s});
    if (!fresh)
        return it->second;

    const Thread &th = _tr.getAllThreads()[t];
    llvm::SparseBitVector<> out;
    llvm::SparseBitVector<> seenT;
    llvm::SparseBitVector<> seenIn;
    llvm::SmallVector<std::pair<uint32_t, bool>, 64> work;

    auto successors = [&](uint32_t i, bool up) {
        _p.forEachSuccessor(i, [&](uint32_t n) {
            work.push_back({n, up});
        });

        for (const CallEdge &e : _tr.getCallGraph().edgesAt(i))
            if (!e.viaPrimitive && th.exec[e.callee] != Count::Zero)
                work.push_back({_p.getFunctions()[e.callee].startInstr, false});

        if (up && llvm::isa<llvm::ReturnInst>(_p.getInstructions()[i])) {
            for (uint32_t k : getCallerContinuations(_p, _tr, th, _p.getFunctionByInstrId(i)))
                work.push_back({k, true});
        }
    };

    successors(s, true);
    while (!work.empty()) {
        auto [i, t] = work.pop_back_val();
        llvm::SparseBitVector<> &seen = t ? seenT : seenIn;
        if (seen.test(i))
            continue;
        seen.set(i);
        out.set(i);
        successors(i, t);
    }
    it->second = out;
    return it->second;
}

/*
 * Identifies the state that shows that eventA-[HB]->eventB.
*/
std::optional<HBState> MemoryModel::searchHB(uint32_t threadA, uint32_t eventA, uint32_t threadB, uint32_t eventB, llvm::DenseMap<HBState, HBPredecessor> *preds) const {
    if (_tr.getAllThreads()[threadA].m == Count::W)
        return std::nullopt;

    // a. No thread boundary crossed, so our state is hb(a, b).
    if (threadA == threadB && happensBefore(eventA, eventB, threadA))
        return HBState{threadA, eventA};

    llvm::SmallVector<HBState, 16> stack{{threadA, eventA}};
    llvm::DenseSet<HBState> seen;

    // search forward from threadA
    while (!stack.empty()) {
        HBState st = stack.pop_back_val();
        auto [t, entered] = st;

        if (!seen.insert(st).second)
            continue;

        // b. if the search finds that an inner event in threadB is after eventB,
        //    we can acknowledge that every instance of eventB follows an instance of that event
        if (entered != eventA && t == threadB && happensAfter(entered, eventB, threadB))
            return st;

        // Thread with several instances is only entered only through its own start edge..
        if (t != threadA && _tr.getAllThreads()[t].m == Count::W)
            continue;

        for (uint32_t k : _syncWith[t]) {
            const MemoryEdge &e = _edges[k];

            uint32_t single = e.toThread != ~0u ?
                e.toThread :
                _events[e.to].threads.size() == 1 ? _events[e.to].threads[0] : ~0u;

            // c. check if the event that we entered the current thread happens before the source
            if (single == ~0u || !happensBefore(entered, e.from, t))
                continue;

            // the src must follow entry on every path (ie: disjoint branches for release may run without acq)
            if (entered != eventA && entered != e.from && _events[entered].kind != EventKind::START
                && _events[entered].instr != ~0u && _events[e.from].instr != ~0u &&
                !dominatesInThread(t, _p.getFunctionByInstrId(_events[entered].instr),
                    _events[entered].instr, _events[e.from].instr, 8))
                continue;

            stack.push_back({single, e.to});

            if (preds)
                preds->try_emplace({single, e.to}, HBPredecessor{st, e.from});
        }
    }

    return std::nullopt;
}

// NOTE: technically this is the actual public API for HB
bool MemoryModel::mustHappenBeforeInstr(uint32_t instrA, uint32_t instrB) const {
    uint32_t eventA = _firstInstrAt[instrA];
    uint32_t eventB = _firstInstrAt[instrB];
    return eventA != ~0u && eventB != ~0u && mustHappenBeforeEvent(eventA, eventB);
}

bool MemoryModel::mustHappenBeforeEvent(uint32_t eventA, uint32_t eventB) const {
    if (_events[eventA].threads.empty() || _events[eventB].threads.empty())
        return false;

    for (uint32_t threadA : _events[eventA].threads) {
        for (uint32_t threadB : _events[eventB].threads) {
            auto [it, fresh] = _hbCache.try_emplace({threadA, eventA, threadB, eventB}, false);
            if (fresh)
                it->second = searchHB(threadA, eventA, threadB, eventB, nullptr).has_value();
            if (!it->second)
                return false;
        }
    }
    return true;
}

/*
 * Determnes the the icmp/icmpne of r against v that flows to a branch.
 * It is assumed that r is a load with rdMust(r) greater than acq on the lattice
 * ..or an acq fence lies on the path from some guarding edge..
*/
std::optional<GuardEdge> MemoryModel::guardsOnEqual(uint32_t r, int64_t v1, int64_t v0) const {
    const llvm::Instruction *ri = _p.getInstructions()[_events[r].instr];

    for (const llvm::User *u : ri->users()) {
        llvm::SmallVector<const llvm::User *, 4> work{u};

        while (!work.empty()) {
            const llvm::User *x = work.pop_back_val();

            auto *cmp = llvm::dyn_cast<llvm::ICmpInst>(x);
            if (!cmp) {
                if (auto *v = llvm::dyn_cast<llvm::Value>(x); v && Util::stripFlagCasts(v) == ri)
                    for (const llvm::User *y : v->users())
                        work.push_back(y);
                continue;
            }

            // flag may only hold v0 or v1
            auto *c = llvm::dyn_cast<llvm::ConstantInt>(cmp->getOperand(1));
            if (!c || Util::stripFlagCasts(cmp->getOperand(0)) != ri)
                continue;

            int64_t k = c->getSExtValue();
            if (k != v1 && k != v0)
                continue;

            bool eq = cmp->getPredicate() == llvm::ICmpInst::ICMP_EQ;
            if (!eq && cmp->getPredicate() != llvm::ICmpInst::ICMP_NE)
                continue;
            if (k != v1)
                eq = !eq;

            // there is a specific case where while (!x) will translate the cmp to use xor.
            llvm::SmallVector<std::pair<const llvm::Value*, bool>, 4> conds{{cmp, eq}};
            while (!conds.empty()) {
                auto [c, e] = conds.pop_back_val();
                for (const llvm::User *bu : c->users()) {
                    if (auto *br = llvm::dyn_cast<llvm::BranchInst>(bu); br && br->isConditional())
                        return GuardEdge{br->getParent(), br->getSuccessor(eq ? 0 : 1)};
                    if (auto *bo = llvm::dyn_cast<llvm::BinaryOperator>(bu); bo &&
                        bo->getOpcode() == llvm::Instruction::Xor && bo->getType()->isIntegerTy(1)) {

                        // xor %x, <some const>
                        if (auto *k = llvm::dyn_cast<llvm::ConstantInt>(bo->getOperand(1)); k && k->isOne())
                            conds.push_back({bo, !e});
                    }
                }
            }
        }
    }
    return std::nullopt;
}

/*
 * Gets the constant initial value given to some location by an init event.
 * Init event refers to things like "pthread_barrier_init" or sem_init
*/
std::optional<int64_t> MemoryModel::getInitValue(SyncKind kind, uint32_t loc) const {
    const SyncEvent *evt = nullptr;
    for (const SyncEvent &e : _syncEvents) {
        if (e.kind != kind || !e.locations.test(loc))
            continue;
        if (evt || !e.strong || e.lockLocation != loc)
            return std::nullopt;
        evt = &e;
    }

    if (!evt)
        return std::nullopt;

    uint32_t iEvt = getEventOf(evt);
    if (iEvt == ~0u)
        return std::nullopt;

    const MemoryEvent &ie = _events[_syncOf.lookup(evt)];
    if (ie.threads.size() != 1)
        return std::nullopt;

    const Thread &t = _tr.getAllThreads()[ie.threads[0]];
    if (t.m != Count::One || _tr.getCountInThread(evt->instr, t) != Count::One)
        return std::nullopt;

    auto *cb = llvm::dyn_cast<llvm::CallBase>(_p.getInstructions()[evt->instr]);
    const std::optional<ArgRef> &v = (*evt->op)[Role::VALUE];
    if (v && v->constant)
        return *v->constant;

    if (!v || v->index >= cb->arg_size())
        return std::nullopt;

    if (auto *c = llvm::dyn_cast<llvm::ConstantInt>(cb->getArgOperand(v->index)))
        return c->getSExtValue();
    return std::nullopt;
}

uint32_t MemoryModel::getEventOf(const SyncEvent *s) const {
    auto it = _syncOf.find(s);
    return it == _syncOf.end() ? ~0u : it->second;
}

bool MemoryModel::checkGuardDominates(uint32_t t, const GuardEdge &g, uint32_t instr, unsigned int d) const {
    uint32_t guardF = _p.getFuncId(g.first->getParent());
    uint32_t f = _p.getFunctionByInstrId(instr);
    if (f == guardF) {
        llvm::BasicBlockEdge edge(g.first, g.second);
        return _p.getDomTree(f).dominates(edge, _p.getInstructions()[instr]->getParent());
    }

    if (d == 0 || llvm::is_contained(_tr.getAllThreads()[t].entries, f))
        return false;

    bool any = false;
    for (const CallEdge &e : _tr.getCallGraph().edgesInto(f)) {
        if (e.viaPrimitive || _tr.getAllThreads()[t].exec[e.caller] == Count::Zero)
            continue;
        if (!checkGuardDominates(t, g, e.site, d-1))
            return false;
        any = true;
    }
    return any;
}
