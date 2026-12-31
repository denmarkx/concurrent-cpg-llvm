#pragma once

#include "analysis/SyncModel.h"
#include "analysis/ThreadResolver.h"
#include "andersen/PointsToAnalysis.h"
#include "program/ProgramAnalysis.h"
#include "llvm/ADT/DenseMap.h"
#include "llvm/ADT/SparseBitVector.h"
#include <utility>

class MHParallel {
public:
    MHParallel(const ProgramAnalysis &P, const PointsToAnalysis &PTA, ThreadResolver &TR,
        const std::vector<SyncEvent> &events);

    void run();
    bool mhp(uint32_t a, uint32_t b) const;
    bool mhpThreads(uint32_t ta, uint32_t a, uint32_t tb, uint32_t b) const;

private:
    bool overlapsChild(uint32_t instrId, uint32_t child) const;
    bool hasJoinedBeforeSpawn(uint32_t a, uint32_t b) const;
    bool joinedBeforeSpawn(uint32_t a, uint32_t b) const;
    uint32_t getChildOnPath(uint32_t a, uint32_t b) const;

private:
    const ProgramAnalysis &_p;
    const PointsToAnalysis &_pta;
    ThreadResolver &_tr;
    const std::vector<SyncEvent> &_events;

    std::vector<llvm::SparseBitVector<>> _reach;
    std::vector<llvm::SparseBitVector<>> _regions;

    mutable llvm::DenseMap<std::pair<uint32_t, uint32_t>, bool> _joinedBeforeSpawn;
};
