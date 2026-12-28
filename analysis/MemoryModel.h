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
#include <deque>
#include <ostream>
#include <sstream>
#include <tuple>
#include <utility>
#include <optional>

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

    friend std::ostream& operator<<(std::ostream &out, const MemoryEvent &e) {
        out << "MemoryEvent(id=" << e.id << ", instr=" << e.instr << ", kind=" << (unsigned int)e.kind << ")";
        return out;
    }

    std::string format() {
        std::ostringstream oss;
        oss << *this;
        return oss.str();
    }
};

struct MemoryEdge {
    uint32_t from;
    uint32_t to;
    uint8_t rel;

    uint32_t fromThread = ~0u;
    uint32_t toThread = ~0u;

    friend std::ostream& operator<<(std::ostream &out, const MemoryEdge &e) {
        out << "MemoryEdge([" << (unsigned int)e.rel << "], " << e.from << " -> " << e.to << ")";
        return out;
    }

    std::string format() {
        std::ostringstream oss;
        oss << *this;
        return oss.str();
    }
};

struct AtomicFlag {
    uint32_t releaseEvt;
    int64_t value;
    llvm::SmallVector<uint32_t, 2> guardedRs;
};

typedef std::pair<uint32_t, uint32_t> HBState;
typedef std::pair<const llvm::BasicBlock*, const llvm::BasicBlock*> GuardEdge;

struct HBPredecessor {
    HBState from;
    uint32_t edgeFrom;
};

class MemoryModel {
public:
    MemoryModel(const ProgramAnalysis &P, PointsToAnalysis &PTA, const ThreadResolver &TR, const OperationIndex &S,
        const std::vector<SyncEvent> &syncEvents);
    void run();

    uint32_t getReleaseFor(uint32_t s) const;
    uint32_t getAcquireFor(uint32_t s, const GuardEdge &e) const;

    bool happensBefore(uint32_t a, uint32_t b, uint32_t t) const;
    bool happensAfter(uint32_t a, uint32_t b, uint32_t t) const;
    bool dominatesInThread(uint32_t t, uint32_t f, uint32_t instrA, uint32_t instrB, unsigned int depth) const;
    bool mustHappenBeforeInstr(uint32_t instrA, uint32_t instrB) const;
    bool mustHappenBeforeEvent(uint32_t eventA, uint32_t eventB) const;

    std::optional<HBState> searchHB(uint32_t threadA, uint32_t eventA, uint32_t threadB, uint32_t eventB, llvm::DenseMap<HBState, HBPredecessor>* preds) const;
    const llvm::SparseBitVector<>& reachableFrom(uint32_t t, uint32_t s) const;

    const std::vector<MemoryEvent> &getEvents() const { return _events; }
    const std::vector<MemoryEdge> &getEdges() const { return _edges; }

private:
    void identifyEvents();

    uint32_t add(MemoryEvent e);
    void addSyncEvents(MemoryEvent e, llvm::ArrayRef<SyncEvent> events);

    void addEdge(MemoryEdge e);

    void buildProgramOrder();
    void buildSynchronizesWith();

    void buildSemaphoreEdges();
    void buildBarrierEdges();
    void buildOnceEdges();

    std::optional<int64_t> getInitValue(SyncKind kind, uint32_t loc) const;

    llvm::SparseBitVector<> getAccessLocations(const llvm::Value*, llvm::Type*) const;
    llvm::SmallVector<std::pair<uint32_t, bool>, 4> getNextEvents(uint32_t tId, llvm::ArrayRef<uint32_t> starts) const;
    std::vector<uint32_t> getAtomicLocations() const;

    std::optional<AtomicFlag> matchAtomicFlag(uint32_t l);
    std::optional<GuardEdge> guardsOnEqual(uint32_t r, int64_t v, int64_t v0) const;

    bool checkGuardDominates(uint32_t t, const GuardEdge &g, uint32_t instr, unsigned int d) const;

    uint32_t getEventOf(const SyncEvent*) const;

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
    llvm::DenseMap<uint32_t, GuardEdge> _flagGuard;

    std::vector<uint32_t> _startEvents;
    std::vector<uint32_t> _exitEvents;
    std::vector<uint32_t> _firstInstrAt;

    llvm::DenseSet<std::tuple<uint32_t, uint32_t, uint8_t, uint32_t, uint32_t>> _seenEdges;
    std::vector<MemoryEdge> _edges;

    mutable std::map<std::pair<uint32_t, uint32_t>, llvm::SparseBitVector<>> _reachCache;
    mutable llvm::DenseMap<std::tuple<uint32_t, uint32_t, uint32_t, uint32_t>, bool> _hbCache;

private:
    std::vector<std::vector<uint32_t>> _programOrder;
    std::vector<std::vector<uint32_t>> _syncWith;
};

static llvm::SmallVector<uint32_t, 4> getCallerContinuations(const ProgramAnalysis &p, const ThreadResolver &tr, const Thread &t, uint32_t f) {
    llvm::SmallVector<uint32_t, 4> out;
    for (const CallEdge &e : tr.getCallGraph().edgesInto(f)) {
        if (e.viaPrimitive || t.exec[e.caller] == Count::Zero) continue;
            p.forEachSuccessor(e.site, [&](uint32_t n) {
                out.push_back(n);
            });
    }
    return out;
}

/*
 * Interprocedural CFG successors of instruction i of thread t.
*/
template <class F>
static void forICFGSuccessors(const ProgramAnalysis &p, const ThreadResolver &tr, const Thread &t, uint32_t i, F f) {
    p.forEachSuccessor(i, [&](uint32_t n) {
        f(n);
    });

    for (const CallEdge &e : tr.getCallGraph().edgesAt(i))
        if (!e.viaPrimitive && t.exec[e.callee] != Count::Zero)
            f(p.getFunctions()[e.callee].startInstr);

    if (llvm::isa<llvm::ReturnInst>(p.getInstructions()[i]))
      for (uint32_t k : getCallerContinuations(p, tr, t, p.getFunctionByInstrId(i)))
        f(k);
}

/*
 * BFS over a threads ICFG. Set "part" is visited, but not expanded.
*/
static llvm::SparseBitVector<> bfs(const ProgramAnalysis &p, const ThreadResolver &tr, const Thread &t, uint32_t start, const llvm::SparseBitVector<> *part) {
    llvm::SparseBitVector<> seen;
    std::deque<uint32_t> q{start};

    while (!q.empty()) {
        uint32_t i = q.front();
        q.pop_front();

        if (seen.test(i))
            continue;
        seen.set(i);

        if (part && part->test(i))
            continue;

        forICFGSuccessors(p, tr, t, i, [&](uint32_t n) {
            q.push_back(n);
        });
    }

    return seen;
}
