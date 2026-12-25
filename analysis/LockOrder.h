#pragma once

#include "analysis/Lockset.h"
#include "analysis/SyncModel.h"
#include "analysis/ThreadResolver.h"
#include "program/ProgramAnalysis.h"
#include "llvm/ADT/SparseBitVector.h"
#include <vector>

struct LockEdge {
    uint32_t from;
    uint32_t to;
    uint32_t at;
    uint32_t thread;
    llvm::SparseBitVector<> mustHeld;
};

struct LockCycle {
    llvm::SmallVector<uint32_t, 4> edges;
};

struct SelfDeadlock {
    uint32_t at;
    uint32_t thread;
    uint32_t lock;
};

class LockOrder {
public:
    LockOrder(const ProgramAnalysis &P, const PointsToAnalysis &PTA, const ThreadResolver &TR,
              const std::vector<SyncEvent> &events, const Lockset &locks)
        : _p(P), _pta(PTA), _tr(TR), _events(events), _locks(locks) {}

    void collect();
    std::vector<LockCycle> cycles(unsigned maxLen = 4) const;
    size_t getNumDistinctCycles(const std::vector<LockCycle> &cycles) const;
    llvm::ArrayRef<LockEdge> edges() const { return _edges; }
    llvm::ArrayRef<SelfDeadlock> selfDeadlocks() const { return _self; }
    bool truncated() const { return _truncated; }

private:
    bool assignableToDistinctThreads(const LockCycle &c) const;
    bool gated(const LockCycle &c) const;
    int lockedParameter(const SyncEvent &e) const;
    bool expandAtCallSites(const SyncEvent &e);
    void addEdges(const SyncEvent &e, uint32_t thread, const llvm::SparseBitVector<> &held,
                  const llvm::SparseBitVector<> &must, const llvm::SparseBitVector<> &mustAll,
                  const llvm::SparseBitVector<> &released, const llvm::SparseBitVector<> &acquired,
                  bool strong);
    bool isRecursiveMutex(uint32_t loc) const;

    const ProgramAnalysis &_p;
    const PointsToAnalysis &_pta;
    const ThreadResolver &_tr;
    const std::vector<SyncEvent> &_events;
    const Lockset &_locks;

    std::vector<LockEdge> _edges;
    std::vector<SelfDeadlock> _self;

    mutable bool _truncated = false;
};
