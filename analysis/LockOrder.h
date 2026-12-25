#pragma once

#include "analysis/Lockset.h"
#include "analysis/MHParallel.h"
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
    uint32_t via = ~0u;
};

struct LockCycle {
    llvm::SmallVector<uint32_t, 4> edges;
};

struct SelfDeadlock {
    uint32_t at;
    uint32_t thread;
    uint32_t lock;
};

struct ParamRef {
    int param = -1;
    uint64_t offset = 0;
    bool must = true;

    bool operator==(const ParamRef &o) const {
        return param == o.param && offset == o.offset;
    }
};

class LockOrder {
public:
    LockOrder(const ProgramAnalysis &P, const PointsToAnalysis &PTA, const ThreadResolver &TR,
              const std::vector<SyncEvent> &events, const Lockset &locks, MHParallel &MHP)
        : _p(P), _pta(PTA), _tr(TR), _events(events), _locks(locks), _mhp(MHP) {}

    void collect();
    std::vector<LockCycle> cycles(unsigned maxLen = 4) const;
    size_t getNumDistinctCycles(const std::vector<LockCycle> &cycles) const;
    std::vector<std::pair<LockCycle, unsigned int>> getDistinctCycles(const std::vector<LockCycle> &cycles) const;
    llvm::ArrayRef<LockEdge> edges() const { return _edges; }
    llvm::ArrayRef<SelfDeadlock> selfDeadlocks() const { return _self; }
    bool truncated() const { return _truncated; }
    unsigned int getContextK() const { return _context_k; }

private:
    bool assignableToDistinctThreads(const LockCycle &c) const;
    bool isConcurrent(const LockCycle &c) const;
    bool gated(const LockCycle &c) const;
    ParamRef lockedParameter(const SyncEvent &e) const;
    bool expandAtCallSites(const SyncEvent &e);
    void addEdges(const SyncEvent &e, uint32_t thread, const llvm::SparseBitVector<> &held,
                  const llvm::SparseBitVector<> &must, const llvm::SparseBitVector<> &mustAll,
                  const llvm::SparseBitVector<> &released, const llvm::SparseBitVector<> &acquired,
                  bool strong, uint32_t via = ~0u);
    void expand(const SyncEvent &e, uint32_t f, ParamRef lock, llvm::ArrayRef<ParamRef> held,
                const llvm::SparseBitVector<> &mayCtx, const llvm::SparseBitVector<> &mustCtx,
                llvm::SmallVectorImpl<uint32_t> &chain, unsigned int& k);
    bool isRecursiveMutex(uint32_t loc) const;
    llvm::SparseBitVector<> getShifted(const llvm::SparseBitVector<> &pts, uint64_t offset) const;

private:
    const ProgramAnalysis &_p;
    const PointsToAnalysis &_pta;
    const ThreadResolver &_tr;
    const std::vector<SyncEvent> &_events;
    const Lockset &_locks;
    const MHParallel &_mhp;

    std::vector<LockEdge> _edges;
    std::vector<SelfDeadlock> _self;

    mutable bool _truncated = false;
    unsigned int _context_k_bound = 4u;
    unsigned int _context_k = 0;
};
