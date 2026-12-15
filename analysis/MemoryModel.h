#pragma once

#include "analysis/SyncModel.h"
#include "program/ProgramAnalysis.h"
#include "program/OperationSummary.h"
#include "analysis/ThreadResolver.h"
#include "andersen/PointsToAnalysis.h"
#include "llvm/ADT/ArrayRef.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/ADT/SparseBitVector.h"
#include "llvm/Support/AtomicOrdering.h"
#include <utility>

/*
* MemoryModel.cxx/.h is based on the RC11 paper that is a corrected
* formalization of the C11 model. There are several additional relations
* other than the ones that I had in the previous implementation.
*
* MO: total order of writes per-location.
* FR: Inverse relation of RF.
* ECO: transitive closure of RF union MO union FR.
*
* Relations are defined over the events of an execution.
*/

enum Relations : uint8_t {
    PO,
    RF,
    MO,
    SW
};

enum class EventKind : uint8_t {
    READ,
    WRITE,
    RMW,
    FENCE,
    START,
    EXIT,
    LIB,
    INIT,
};

struct MemoryEvent {
    uint32_t id;
    uint32_t instr = ~0u;
    EventKind kind = EventKind::READ;
    AtomicOrdering rMode = AtomicOrdering::NotAtomic;
    AtomicOrdering wMode = AtomicOrdering::NotAtomic;
    AtomicOrdering rMustMode = AtomicOrdering::NotAtomic;
    AtomicOrdering wMustMode = AtomicOrdering::NotAtomic;
    llvm::SmallVector<uint32_t, 2> threads;
    llvm::SparseBitVector<> locations;
    std::optional<int64_t> constVal;
};

struct MemoryEdge {
    uint32_t from;
    uint32_t to;
    uint8_t rel;
};

struct AtomicFlag {
    uint32_t releaseEvt;
    int64_t value;
    llvm::SmallVector<uint32_t, 2> guardedRs;
};

class MemoryModel {
public:
    MemoryModel(const ProgramAnalysis &P, PointsToAnalysis &PTA, const ThreadResolver &TR, const OperationIndex &S,
        const std::vector<SyncEvent> &syncEvents);
    void run();

    uint32_t getReleaseFor(uint32_t s) const;
    uint32_t getAcquireFor(uint32_t s) const;

    template <class F>
    void forICFGSuccessors(const Thread &t, uint32_t i, F f) const;

private:
    void identifyEvents();

    uint32_t add(MemoryEvent e);
    void addSyncEvents(MemoryEvent e, llvm::ArrayRef<SyncEvent> events);

    void addEdge(MemoryEdge e);

    void buildProgramOrder();
    void buildSynchronizesWith();

    llvm::SparseBitVector<> getAccessLocations(const llvm::Value*, llvm::Type*) const;
    llvm::SmallVector<uint32_t, 4> getCallerContinuations(const Thread &, uint32_t) const;
    llvm::SmallVector<std::pair<uint32_t, bool>, 4> getNextEvents(uint32_t tId, llvm::ArrayRef<uint32_t> starts) const;
    std::vector<uint32_t> getAtomicLocations() const;

    std::optional<AtomicFlag> matchAtomicFlag(uint32_t l);

private:
    const ProgramAnalysis &_p;
    const PointsToAnalysis &_pta;
    const ThreadResolver &_tr;
    const OperationIndex &_s;

    std::vector<MemoryEvent> _events;
    const std::vector<SyncEvent>& _syncEvents;

    llvm::DenseMap<uint32_t, std::vector<uint32_t>> _writers;
    llvm::DenseMap<uint32_t, std::vector<uint32_t>> _readers;
    llvm::DenseMap<uint32_t, uint32_t> _initEvents;

    llvm::DenseMap<const SyncEvent *, uint32_t> _syncOf;

    std::vector<uint32_t> _startEvents;
    std::vector<uint32_t> _exitEvents;
    std::vector<uint32_t> _firstInstrAt;

    llvm::DenseSet<std::tuple<uint32_t, uint32_t, uint8_t>> _seenEdges;
    std::vector<MemoryEdge> _edges;

private:
    std::vector<std::vector<uint32_t>> _programOrder;
};

/*
 * Interprocedural CFG successors of instruction i of thread t.
*/
template <class F>
void MemoryModel::forICFGSuccessors(const Thread &t, uint32_t i, F f) const {
    _p.forEachSuccessor(i, [&](uint32_t n) {
        f(n);
    });

    for (const CallEdge &e : _tr.getCallGraph().edgesAt(i))
        if (!e.viaPrimitive && t.exec[e.callee] != Count::Zero)
            f(_p.getFunctions()[e.callee].startInstr);

    if (llvm::isa<llvm::ReturnInst>(_p.getInstructions()[i]))
      for (uint32_t k : getCallerContinuations(t, _p.getFunctionByInstrId(i)))
        f(k);
}
