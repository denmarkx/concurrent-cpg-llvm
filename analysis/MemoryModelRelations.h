#pragma once

#include "analysis/Lockset.h"
#include "analysis/MemoryModel.h"
#include "analysis/SyncModel.h"
#include "analysis/MHParallel.h"
#include "analysis/ThreadResolver.h"
#include "andersen/PointsToAnalysis.h"
#include "program/ProgramAnalysis.h"
#include "llvm/ADT/ArrayRef.h"
#include <cstdint>

enum class MayRelation : uint8_t {
    MAY_SW,
    MAY_RF,
    MAY_MO,
    MUST_MO
};

struct MayEdge {
    uint32_t from;
    uint32_t to;
    MayRelation rel;
};

class MayRelations {
public:
    MayRelations(const ProgramAnalysis &P, const PointsToAnalysis &PTA, const ThreadResolver &TR, const MemoryModel &MM,
        const std::vector<SyncEvent> &events, const Accesses &access);

    void run();
    bool isLinked(uint32_t a, uint32_t b) const;

    llvm::ArrayRef<MayEdge> getEdges() const { return _edges; }

private:
    void buildSW();
    void buildRF();
    void buildMO();

    bool isCrossThread(uint32_t x, uint32_t y) const;
    bool reachesIn(uint32_t from, uint32_t to) const;
    bool checkBytes(const Access &a, const Access &b);

private:
    const ProgramAnalysis &_p;
    const ThreadResolver &_tr;
    const PointsToAnalysis &_pta;
    const MemoryModel &_mm;
    const std::vector<SyncEvent> &_events;
    const Accesses &_accesses;

    std::vector<MayEdge> _edges;
};
