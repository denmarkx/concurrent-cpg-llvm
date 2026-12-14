#pragma once

#include "program/ProgramAnalysis.h"
#include "program/OperationSummary.h"
#include "analysis/ThreadResolver.h"
#include "andersen/PointsToAnalysis.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/ADT/SparseBitVector.h"
#include "llvm/Support/AtomicOrdering.h"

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

enum class EventKind : uint8_t {
    READ,
    WRITE,
    RMW,
    FENCE,
};

struct MemoryEvent {
    uint32_t id;
    uint32_t instr = ~0u;
    EventKind kind = EventKind::READ;
    AtomicOrdering rMode = AtomicOrdering::NotAtomic;
    AtomicOrdering wMode = AtomicOrdering::NotAtomic;
    llvm::SmallVector<uint32_t, 2> threads;
    llvm::SparseBitVector<> locations;
};

class MemoryModel {
public:
    MemoryModel(const ProgramAnalysis &P, PointsToAnalysis &PTA, const ThreadResolver &TR, const OperationIndex &S);
    void run();

private:
    void identifyEvents();

    llvm::SparseBitVector<> getAccessLocations(const llvm::Value*, llvm::Type*) const;

private:
    const ProgramAnalysis &_p;
    const PointsToAnalysis &_pta;
    const ThreadResolver &_tr;
    const OperationIndex &_s;
};

