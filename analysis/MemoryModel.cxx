// NOTES:
//  - the SW stuff is wildly incomplete atm
//  - but instead of treating mutexes as acq/rel i think LSA might be better to do.

#include "MemoryModel.h"
#include "analysis/SyncModel.h"
#include "analysis/ThreadResolver.h"
#include "andersen/PointsToAnalysis.h"
#include "program/CallGraph.h"
#include "program/OperationSummary.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/ADT/SparseBitVector.h"
#include "llvm/Support/AtomicOrdering.h"
#include "analysis/MemoryModelUtil.h"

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
    llvm::errs() << "_syncEvents size = " << _syncEvents.size() << "\n";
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
            event.locations = getAccessLocations(load->getPointerOperand(), load->getType());
        }

        else if(auto *store = llvm::dyn_cast<llvm::StoreInst>(instr)) {
            event.kind = EventKind::WRITE;
            event.wMode = store->getOrdering();
            event.locations = getAccessLocations(store->getPointerOperand(), store->getValueOperand()->getType());
        }

        else if (auto syncEvent = getEventsAt(_syncEvents, i); !syncEvent.empty()) {
            llvm::errs() << "sync at i=" << i << " size=" << syncEvent.size() << "\n";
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

    if (e.kind == EventKind::WRITE)
        for (uint32_t l : e.locations)
            _writers[l].push_back(e.id);
    
    if (e.kind == EventKind::READ)
        for (uint32_t l : e.locations)
            _readers[l].push_back(e.id);

    llvm::errs() << "event[" << _events.size() << ", kind=" << (unsigned int)e.kind << "] = " << e.instr << "\n";
    if (e.instr != ~0u)
        llvm::errs() << "\te.instr = " << *_p.getInstructions()[e.instr] << "\n";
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

    for (uint32_t s : _startEvents)
        stack.push_back({s, false});

    llvm::DenseSet<std::pair<uint32_t, unsigned int>> seen;
    while (!stack.empty()) {
        auto [i, back] = stack.pop_back_val();

        if (!seen.insert({i, unsigned(back)}).second)
            continue;

        if (uint32_t f = _firstInstrAt[i]; f != ~0u) {
            out.push_back({f, back});
            continue;
        }

        if (llvm::isa<llvm::ReturnInst>(_p.getInstructions()[i]) &&
            llvm::is_contained(_tr.getAllThreads()[tId].entries, _p.getFunctionByInstrId(i))) {
            out.push_back({_exitEvents[tId], back});
        }

        forICFGSuccessors(_tr.getAllThreads()[tId], i, [&](uint32_t n) {
            stack.push_back({n, back});
        });
    }

    return out;
}

void MemoryModel::addEdge(MemoryEdge e) {
    if (!_seenEdges.insert({e.from, e.to, e.rel}).second)
        return;

    llvm::errs() << "Edge: " << e.from << " -> " << e.to << "\n";
    if (e.rel == Relations::PO) {
        _programOrder[e.from].push_back(e.to);
    } else if (e.rel == Relations::SW) {
        for (uint32_t t : _events[e.from].threads)
            _syncWith[t].push_back(_edges.size());
    }
    _edges.push_back(e);
}

llvm::SmallVector<uint32_t, 4> MemoryModel::getCallerContinuations(const Thread &t, uint32_t f) const {
    llvm::SmallVector<uint32_t, 4> out;
    for (const CallEdge &e : _tr.getCallGraph().edgesInto(f)) {
        if (e.viaPrimitive || t.exec[e.caller] == Count::Zero) continue;
            _p.forEachSuccessor(e.site, [&](uint32_t n) {
                out.push_back(n);
            });
    }
    return out;
}

void MemoryModel::buildProgramOrder() {
    _programOrder.assign(_events.size(), {});

    for (const MemoryEvent &e : _events) {
        if (e.instr == ~0u)
            continue;

        for (uint32_t t : e.threads) {
            llvm::SmallVector<uint32_t, 4> successors;
            forICFGSuccessors(_tr.getAllThreads()[t], e.instr, [&](uint32_t n) {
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
            for (uint32_t t : _tr.getSpawnedAt(s.instr)) {
                llvm::errs() << "sw edge" << "\n";
                addEdge({_syncOf.lookup(&s), _startEvents[t], Relations::SW});
            }
        }

        if (s.kind == SyncKind::JOIN) {
            llvm::errs() << "!!!!!!!!s.kind == join\n";
            for (uint32_t t : _tr.getJoinedAt(s.instr)) {
                llvm::errs() << "join sw edge\n";
                addEdge({_exitEvents[t], _syncOf.lookup(&s), Relations::SW});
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
    if (obj.kind == ObjectKind::UNIVERSAL)
        return std::nullopt;

    std::optional<int64_t> initV = _events[_initEvents.lookup(l)].constVal;
    if (!initV)
        return std::nullopt;

    // a: every write event on loc l has a cosnt val.
    llvm::SmallVector<uint32_t, 2> setters;

    auto wIt = _writers.find(l);

    if (wIt != _writers.end()) {
        for (uint32_t w : wIt->second) {
            if (!_events[w].constVal)
                return std::nullopt;
            if (*_events[w].constVal != *initV)
                setters.push_back(w);
        }
    }

    // b. store constants minus initV are on value stored on one event.
    if (setters.size() != 1)
        return std::nullopt;

    uint32_t s = setters[0];

    // TODO...
    return std::nullopt;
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

uint32_t MemoryModel::getAcquireFor(uint32_t r) const {
    return ~0u;   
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

llvm::SparseBitVector<> MemoryModel::reachableFrom(uint32_t t, uint32_t s) const {
    auto [it, fresh] = _reachCache.try_emplace({t, s});
    llvm::errs() << "383\n";
    llvm::errs() << "reachableFrom(t = " << t << ", s = " << s << "\n";
    if (fresh)
        forICFGSuccessors(_tr.getAllThreads()[t], s, [&](uint32_t n) {
            it->second |= bfs(_tr.getAllThreads()[t], n, nullptr);
        });
    return it->second;
}

/*
 * Identifies the state that shows that eventA-[HB]->eventB.
*/
std::optional<HBState> MemoryModel::searchHB(uint32_t threadA, uint32_t eventA, uint32_t threadB, uint32_t eventB, llvm::DenseMap<HBState, HBPredecessor> *preds) const {
    if (_tr.getAllThreads()[threadA].m == Count::W)
        return std::nullopt;

    // a. No thread boundary crossed, so our state is hb(a, b).
    llvm::errs() << "searchHB eventA = " << eventA << "\n";
    llvm::errs() << "searchHB eventB = " << eventB << "\n\n";
    if (threadA == threadB && happensBefore(eventA, eventB, threadA))
        return HBState{threadA, eventA};

    llvm::errs() << "init stack: " << threadA << ", " << eventA << "\n";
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

            // the arbitrary count is for later..
            uint32_t single = _events[e.to].threads.size() == 1 ? _events[e.to].threads[0] : ~0u;

            // c. check if the event that we entered the current thread happens before the source
            llvm::errs() << "entered = " << entered << "\n";
            llvm::errs() << "e.from = " << e.from << "\n";
            if (single == ~0u || !happensBefore(entered, e.from, t))
                continue;

            llvm::errs() << "pushing onto stack {..., e.to = " << e.to << "\n"; 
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
    llvm::errs() << "eventA = " << eventA << "\n";
    llvm::errs() << "eventB = " << eventB << "\n";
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
