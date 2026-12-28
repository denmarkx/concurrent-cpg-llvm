#pragma once

#include "analysis/SyncModel.h"
#include "analysis/ThreadResolver.h"
#include "andersen/PointsToAnalysis.h"
#include "program/OperationSummary.h"
#include "program/ProgramAnalysis.h"
#include "llvm/ADT/MapVector.h"
#include "llvm/ADT/SparseBitVector.h"
#include <cstdint>
#include <optional>

struct LockState {
    bool valid = false;
    llvm::SparseBitVector<> s;

    static LockState empty() {
        return {true, {}};
    }
};

struct LockParam {
    unsigned int param;
    uint64_t offset;

    bool operator==(const LockParam &lp) const {
        return param == lp.param && offset == lp.offset;
    }
};

struct TwoState {
    LockState must;
    LockState may;
};

struct LockSummary {
    llvm::SmallVector<LockParam, 2> paramAcquire;
    llvm::SmallVector<LockParam, 2> paramRelease;
    llvm::SparseBitVector<> released;
    llvm::SparseBitVector<> mayRelease;
    llvm::SparseBitVector<> mayAcquire;
    llvm::SparseBitVector<> heldAtExit;
    std::optional<llvm::SparseBitVector<>> mayHeldAtExit;
};

// TODO: move ts out of here
struct Access {
    uint32_t instr;
    uint32_t size = 0;
    bool isWrite = false;
    bool isRead = false;
    bool atomic = false;
    llvm::SparseBitVector<> locations;
    llvm::SparseBitVector<> heldBefore;
};

class Accesses {
public:
    void add(Access access, const PointsToAnalysis &pta);

    const llvm::MapVector<uint32_t, std::vector<uint32_t>> &getByObject() const;
    llvm::ArrayRef<Access> all() const;
    const Access &operator[](uint32_t k) const;

private:
    std::vector<Access> _accesses;
    llvm::MapVector<uint32_t, std::vector<uint32_t>> _byObject;
};

class Lockset {
public:
    Lockset(const ProgramAnalysis &P, const PointsToAnalysis &PTA, const ThreadResolver &TR,
        const std::vector<SyncEvent> &events, const OperationIndex &S);

    void run();

    const Accesses& getAccesses() const;

    const llvm::SparseBitVector<> &getMustAt(uint32_t instrId) const;
    const llvm::SparseBitVector<> &getMayAt(uint32_t instrId) const;

private:
    void buildAccesses();
    void collect(uint32_t funcId, LockSummary &s, llvm::SparseBitVector<> &strongUnlocks) const;
    void analyze(uint32_t funcId, const LockState &must, const LockState &may);
    void edgeTransfer(uint32_t instrId, unsigned int succIdx, LockState &must, LockState &may);
    void stateTransfer(uint32_t instrId, LockState& must, LockState &may) const;
    bool converge(TwoState &states, const LockState &must, const LockState &may);

    std::optional<LockParam> getEventParam(const SyncEvent &e) const;
    llvm::SparseBitVector<> atCallSite(const llvm::CallBase &cs, const LockParam &p) const;    
    LockSummary summarize(uint32_t funcId);

private:
    const ProgramAnalysis &_p;
    const PointsToAnalysis &_pta;
    const ThreadResolver &_tr;
    const std::vector<SyncEvent> &_events;
    const OperationIndex &_s;

    Accesses _acc;
    std::vector<LockSummary> _summaries;
    std::vector<TwoState> _blockIn; // func -> block input
    std::vector<TwoState> _entryState;
    llvm::DenseMap<uint32_t, TwoState> _stateBeforeInstr;
};

constexpr uint32_t sharedBit = 1u << 31;

inline bool excludes(const llvm::SparseBitVector<> &a, const llvm::SparseBitVector<> &b) {
    for (uint32_t l : a) {
        uint32_t base = l & ~sharedBit;
        if (b.test(base) || (!(l & sharedBit) && b.test(base | sharedBit)))
            return true;
    }
    return false;
}
