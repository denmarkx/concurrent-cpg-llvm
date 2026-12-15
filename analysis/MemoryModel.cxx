#include "MemoryModel.h"
#include "analysis/ThreadResolver.h"
#include "andersen/PointsToAnalysis.h"
#include "program/OperationSummary.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/ADT/SparseBitVector.h"

MemoryModel::MemoryModel(const ProgramAnalysis &P, PointsToAnalysis &PTA, const ThreadResolver &TR, const OperationIndex &S,
    const std::vector<SyncEvent> &syncEvents) :
    _p(P),
    _pta(PTA),
    _tr(TR),
    _s(S),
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
            event.locations = getAccessLocations(load->getPointerOperand(), load->getType());
        }

        else if(auto *store = llvm::dyn_cast<llvm::StoreInst>(instr)) {
            event.kind = EventKind::WRITE;
            event.wMode = store->getOrdering();
            event.locations = getAccessLocations(store->getPointerOperand(), store->getValueOperand()->getType());
        }

        else if (auto syncEvent = getEventsAt(_syncEvents, i); !_syncEvents.empty()) {
            addSyncEvents(std::move(event), syncEvent);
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
        retval.set(low);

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
        if (s.kind == Event::THREAD_SPAWN) {
            for (uint32_t t : _tr.getSpawnedAt(s.instr)) {
                llvm::errs() << "sw edge" << "\n";
                addEdge({_syncOf.lookup(&s), _startEvents[t], Relations::SW});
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
