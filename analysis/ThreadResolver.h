#pragma once

#include "analysis/SyncModel.h"
#include "program/ProgramAnalysis.h"
#include "program/OperationSummary.h"
#include "program/CallGraph.h"
#include "andersen/PointsToAnalysis.h"
#include "llvm/ADT/SparseBitVector.h"
#include "llvm/IR/Instruction.h"
#include "analysis/ThreadLoopAnalysisStruct.h"

#include <vector>

enum Count : uint8_t {
    Zero,
    One,
    W,
};

constexpr Count operator+(const Count &lhs, const Count &rhs) {
    if (lhs == Count::Zero)
        return rhs;
    if (rhs == Count::Zero)
        return lhs;
    return Count::W;
}

constexpr Count operator*(const Count &lhs, const Count &rhs) {
    if (lhs == Count::Zero || rhs == Count::Zero)
        return Count::Zero;

    return (lhs == Count::One && rhs == Count::One) ?
        Count::One : Count::W;
}

struct ThreadKey {
    uint32_t site;
    uint32_t routine;
    uint32_t parent;
};

namespace llvm {
    template <> struct DenseMapInfo<ThreadKey> {
        static ThreadKey getEmptyKey() {
            return ThreadKey{ ~0u, ~0u, ~0u };
        }

        static ThreadKey getTombstoneKey() {
            return ThreadKey{ ~0u-1, ~0u-1, ~0u-1 };
        }

        static unsigned getHashValue(const ThreadKey &k) {
            return llvm::hash_combine(k.site, k.routine, k.parent);
        }

        static bool isEqual(const ThreadKey &lhs, const ThreadKey &rhs) {
            return lhs.site == rhs.site && lhs.routine == rhs.routine && lhs.parent == rhs.parent;
        }
    };
}

struct Thread {
    uint32_t id;
    uint32_t site = ~0u;
    uint32_t parent = ~0u;

    Count m = Count::One;
    bool recursive = false;
    bool fullJoin = false;

    std::vector<Count> exec;
    std::vector<uint32_t> entries;

    llvm::SparseBitVector<> handleLocs;

    bool aggregateJoined = false;
    llvm::SmallVector<uint32_t, 2> joinBarrier;
    bool isJoined() const { return fullJoin || aggregateJoined; }
};

struct OnceCall {
    uint32_t site;
    uint32_t routine;
};

class ThreadResolver {
public:
    ThreadResolver(
        const ProgramAnalysis &P,
        PointsToAnalysis &PTA,
        const OperationIndex &S,
        std::vector<SyncEvent> &syncEvents
    );

    void run();

    Count getCountInThread(int i, const Thread &t) const;
    
    bool isFullJoin(const Thread &t, uint32_t join) const;
    bool isAncestor(uint32_t a, uint32_t b) const;

    const CallGraph &getCallGraph() const;
    llvm::SmallVector<uint32_t, 2> getThreadsExecuting(uint32_t instrId) const;

    llvm::ArrayRef<Thread> getAllThreads() const;
    llvm::ArrayRef<uint32_t> getSpawnedAt(uint32_t site) const;
    llvm::SmallVector<uint32_t, 2> getJoinedAt(uint32_t join) const;

    uint32_t getOnceFlag(uint32_t instr, llvm::ArrayRef<SyncEvent> events) const;
    Count getSiteCount(uint32_t id, unsigned int depth) const;

private:
    void discoverMainThread();
    void computeCounts();
    void makeSingleton();
    void resolveStrong();
    void resolveJoin(Thread &t);

    llvm::SmallVector<uint32_t, 2> routines(const SpawnInfo &sp);

    Thread makeChild(uint32_t parent, uint32_t site, uint32_t routine, uint32_t k);
    uint32_t getAncestor(uint32_t t, uint32_t site, uint32_t routine) const;

    Count getCycleFactor(int i) const;

    unsigned int getWritersOf(uint32_t loc) const;
    bool isBarrierOnEveryPath(const llvm::Instruction *site, llvm::ArrayRef<llvm::BasicBlock*> barrier) const;
    bool isHandleMutated(const Thread &t, const llvm::Instruction *spawn, const llvm::Instruction *join) const;

    void buildCallGraph();
    void discover();

private:
    const ProgramAnalysis &_p;
    PointsToAnalysis &_pta;
    const OperationIndex &_s;
    std::vector<SyncEvent> &_syncEvents;

    CallGraph _callGraph{0};

    llvm::DenseMap<uint32_t, llvm::SmallVector<uint32_t, 2>> _childrenAt;
    llvm::DenseMap<ThreadKey, uint32_t> _byKey;
    std::vector<Thread> _threads;
    std::vector<OnceCall> _onceCalls;

    std::map<const llvm::Function*, std::unique_ptr<ThreadLoopAnalysis>> _loopAnalyses;
};
