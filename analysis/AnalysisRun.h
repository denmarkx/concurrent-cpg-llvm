#pragma once

#include "analysis/Lockset.h"
#include "analysis/MHParallel.h"
#include "analysis/MemoryModel.h"
#include "analysis/MemoryModelRelations.h"
#include "analysis/Ownership.h"
#include "analysis/SyncModel.h"
#include "analysis/ThreadResolver.h"
#include "andersen/PointsToAnalysis.h"
#include "program/OperationSummary.h"
#include "program/ProgramAnalysis.h"
#include "analysis/LockOrder.h"
#include "llvm/ADT/BitVector.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/IR/DebugInfoMetadata.h"
#include <initializer_list>
#include <memory>
#include <vector>

/*
 * REPORTED: accesses meet on a location without degradation
 * DEGRADED: meet on locations the analysis as a result of approximation
 * REFUTED: TBAA tags show two accesses can't overlap
*/
enum class Triage : uint8_t {
    REPORTED,
    DEGRADED,
    REFUTED,
};

enum class AccessRole : uint8_t {
    FIRST,
    SECOND,
    REMOTE,
    HELD,
    TAKES
};

enum class DeadlockType : uint8_t { 
    CYCLE,
    RELOCK
};

enum FindingFlag : unsigned {
    MAY_ALIAS = 1u << 0,
    SUMMARY_OBJ = 1u << 1,
    MAY_LOCKED = 1u << 2,
    MAY_HELD = 1u << 4,
    UNMODELED = 1u << 5,
};

enum FindingType : uint8_t {
    RACE,
    ATOMICITY,
    DEADLOCK
};

struct HeldLock {
    uint32_t loc;
    bool shared;
    bool must; // getmustat
};

struct Crossing {
    uint32_t instr;
    Language from;
    Language to;
    bool spawn = false;
    uint32_t thread = ~0u;
};

struct WitnessAccess {
    uint32_t instr;
    AccessRole role;
    bool isWrite = false;
    bool atomic = false;
    uint32_t step = ~0u;
    llvm::SmallVector<uint32_t, 2> threads;
    llvm::SmallVector<uint32_t, 2> locations;
    llvm::SmallVector<HeldLock, 2> locks;
    llvm::SmallVector<Crossing, 1> crossings;
};

struct Finding {
    FindingType type;
    size_t index;
    unsigned int flags = 0;
    bool ffi = false;
    std::string where;
    uint32_t object = ~0u;
    llvm::SmallVector<WitnessAccess, 4> accesses;
    llvm::SmallVector<uint32_t, 4> lockEdges;
    unsigned int cycles = 1;
    DeadlockType form = DeadlockType::CYCLE;
    Triage triage = Triage::REPORTED;
    std::string cause;
    std::string locKey;
    uint32_t locId = ~0u;
};

class AnalysisRun {
public:
    AnalysisRun(llvm::Module&);

    const std::vector<Finding> &races() const { return _races; }
    const std::vector<Finding> &atomicity() const { return _atomicity; }
    const std::vector<Finding> &deadlocks() const { return _deadlocks; }

    void classifyEvidence();
    void classify(Finding &f);
    std::string getDegradeCause(HeapTypes &heap, uint32_t l);
    const std::string& getCauseOf(HeapTypes &heap, uint32_t l);

    llvm::SmallVector<HeldLock, 2> heldLocks(uint32_t instr) const;
    WitnessAccess lockWitness(uint32_t instr, AccessRole role, uint32_t step, uint32_t lock, uint32_t thread) const;
    uint32_t heldAcquire(uint32_t lock, uint32_t at, uint32_t via, uint32_t thread) const;
    
    void addCrossings(Finding &f) const;
    bool crossesLanguage(const llvm::Function &caller, const llvm::Function &callee) const;

    const ProgramAnalysis& program() const { return *_p; }
    const PointsToAnalysis& pointsTo() const { return *_pta; }
    const OperationIndex& operations() const { return *_index; }
    const ThreadResolver& threads() const { return *_threads; }
    const Lockset& locks() const { return *_ls; }
    const MemoryModel& memory() const { return *_mm; }
    const LockOrder& lockOrder() const { return *_lo; }
    const MayRelations& may() const { return *_may; }
    const std::vector<SyncEvent>& syncEvents() const { return _syncEvents; }
    const Ownership& ownership() const { return *_ownership; }

private:
    void populate();

    std::vector<Finding> computeRaces() const;
    std::vector<Finding> computeAtomicity() const;
    std::vector<Finding> computeDeadlocks() const;

    std::string position(uint32_t instr) const;
    unsigned int accessFlags(uint32_t a, uint32_t b, uint32_t obj, uint32_t accA=~0u, uint32_t accB=~0u) const;
    bool acrossBoundary(llvm::ArrayRef<uint32_t> instrs) const;

    WitnessAccess getWitness(uint32_t instr, AccessRole role, uint32_t accIdx=~0u) const;

private:
    std::unique_ptr<ProgramAnalysis> _p;
    std::unique_ptr<PointsToAnalysis> _pta;
    std::unique_ptr<MemoryModel> _mm;
    std::unique_ptr<OperationIndex> _index;
    std::unique_ptr<ThreadResolver> _threads;
    std::unique_ptr<MHParallel> _mhp;
    std::unique_ptr<Lockset> _ls;
    std::unique_ptr<LockOrder> _lo;
    std::unique_ptr<MayRelations> _may;
    std::unique_ptr<Ownership> _ownership;

    llvm::BitVector _shared;
    std::vector<SyncEvent> _syncEvents;

    std::vector<Finding> _races;
    std::vector<Finding> _atomicity;
    std::vector<Finding> _deadlocks;

    std::map<uint32_t, std::string> _causes;
    std::set<uint32_t> _conflicting;

    llvm::DenseMap<uint32_t, const Access*> _accessAt;
    llvm::BitVector _unmodeled;
};

inline std::string AnalysisRun::position(uint32_t instr) const {
    const llvm::DILocation *debugLoc = _p->getInstructions()[instr]->getDebugLoc().get();
    if (!debugLoc)
        return _p->getInstructions()[instr]->getFunction()->getName().str() + ":?";
    while (debugLoc->getInlinedAt())
        debugLoc = debugLoc->getInlinedAt();
    return debugLoc->getFilename().str() + ":" + std::to_string(debugLoc->getLine());
}

inline std::string toString(Triage t) {
    static const char *triageNames[] = {"REPORTED", "DEGRADED", "REFUTED"};
    return triageNames[unsigned(t)];
}
