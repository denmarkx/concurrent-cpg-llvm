#pragma once

#include "analysis/Lockset.h"
#include "analysis/MHParallel.h"
#include "analysis/MemoryModel.h"
#include "analysis/SyncModel.h"
#include "analysis/ThreadResolver.h"
#include "andersen/PointsToAnalysis.h"
#include "program/OperationSummary.h"
#include "program/ProgramAnalysis.h"
#include "llvm/ADT/BitVector.h"
#include "llvm/IR/DebugInfoMetadata.h"
#include <vector>

enum FindingType : uint8_t {
    RACE,
    ATOMICITY,
    DEADLOCK
};

struct Finding {
    FindingType type;
    size_t index;
    std::string where;
};

class AnalysisRun {
public:
    AnalysisRun(llvm::Module&);

    std::vector<Finding> races() const;
    std::vector<Finding> atomicity() const;
    std::vector<Finding> deadlocks() const;

private:
    std::string position(uint32_t instr) const;

private:
    std::unique_ptr<ProgramAnalysis> _p;
    std::unique_ptr<PointsToAnalysis> _pta;
    std::unique_ptr<MemoryModel> _mm;
    std::unique_ptr<OperationIndex> _index;
    std::unique_ptr<ThreadResolver> _threads;
    std::unique_ptr<MHParallel> _mhp;
    std::unique_ptr<Lockset> _ls;

    llvm::BitVector _shared;
    std::vector<SyncEvent> _syncEvents;
};

inline std::string AnalysisRun::position(uint32_t instr) const {
    const llvm::DILocation *debugLoc = _p->getInstructions()[instr]->getDebugLoc().get();
    if (!debugLoc)
        return _p->getInstructions()[instr]->getFunction()->getName().str() + ":?";
    while (debugLoc->getInlinedAt())
        debugLoc = debugLoc->getInlinedAt();
    return debugLoc->getFilename().str() + ":" + std::to_string(debugLoc->getLine());
}
