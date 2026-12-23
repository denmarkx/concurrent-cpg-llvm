#pragma once

#include "analysis/SyncModel.h"
#include "andersen/PointsToAnalysis.h"
#include "program/ProgramAnalysis.h"

llvm::BitVector computeSharedObjects(const ProgramAnalysis &p, 
    const PointsToAnalysis &pta, const std::vector<SyncEvent> &events);