#pragma once

#include "andersen/PointsToAnalysis.h"
#include "program/OperationSummary.h"
#include "program/ProgramAnalysis.h"
#include "llvm/ADT/ArrayRef.h"
#include "llvm/ADT/SparseBitVector.h"
#include <vector>

struct SyncEvent {
    uint32_t instr;
    Event kind;
    const Operation *op;
    llvm::SparseBitVector<> locations;
};

std::vector<SyncEvent> buildSyncEvents(const ProgramAnalysis &p, const PointsToAnalysis &pta, const OperationIndex &s);
llvm::ArrayRef<SyncEvent> getEventsAt(llvm::ArrayRef<SyncEvent> events, uint32_t i);
