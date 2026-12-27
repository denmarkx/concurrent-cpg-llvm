#pragma once

#include "andersen/Andersen.h"
#include "andersen/Constraint.h"
#include "program/OperationSummary.h"
#include "program/ProgramAnalysis.h"
#include "llvm/ADT/DenseMap.h"
#include "llvm/ADT/SetVector.h"
#include "llvm/ADT/SparseBitVector.h"
#include "llvm/IR/InstrTypes.h"
#include "llvm/IR/Value.h"
#include <map>
#include <memory>

enum class ObjectKind {
    GLOBAL,
    STACK,
    HEAP,
    FUNC,
    STATIC,
    UNIVERSAL
};

struct PtsObj {
    ObjectKind kind;
    const llvm::Value *site;
    std::map<uint64_t, uint32_t> fields;
    unsigned int stride = 0;
    uint32_t base = 0;
    bool singleton = false;
    bool collapsed = false;
};

struct PtsLoc {
    uint32_t objectId;
    uint64_t offset;
};

struct SpawnInfo {
    uint32_t site;
    const Operation *event;
    NodeIndex data;
    llvm::SmallVector<const llvm::Function*, 2> routines;
};

class PointsToAnalysis {
public:
    PointsToAnalysis(const ProgramAnalysis &p, const OperationIndex &s) :
        _program(p), _opIndex(s) {}

    void run();
    
    const llvm::SparseBitVector<> &ptsOf(const llvm::Value *v) const;
    const llvm::SparseBitVector<> &contentsOf(uint32_t locId) const;
    
    uint32_t findLoc(uint32_t objectId, uint64_t offset) const;
    std::optional<std::pair<uint64_t, uint64_t>> arrayRange(uint32_t objId, uint64_t offset) const;

    const llvm::Function *funcOfObj(uint32_t objectId) const;
    std::string getObjectName(uint32_t objectId) const;
    const llvm::SparseBitVector<> &getHandleOf(const llvm::CallBase &cs) const;

    uint32_t contentsKey(uint32_t locId) const;

public:
    std::vector<PtsObj> objs;
    std::vector<PtsLoc> locs;
    llvm::DenseMap<uint32_t, llvm::SmallVector<const llvm::Function*, 2>> callTgts;
    std::vector<SpawnInfo> spawns;
    std::vector<SpawnInfo> onceCalls;
    std::vector<SpawnInfo> callbacks;
    llvm::SmallSetVector<const llvm::Function*, 8> escaped;
    std::vector<uint32_t> unknownCalls;

private:
    ObjectKind kindOf(const llvm::Value *site, NodeIndex base) const;
    const llvm::SparseBitVector<> &translate(NodeIndex rep) const;

private:
    const ProgramAnalysis &_program;
    const OperationIndex &_opIndex;

    std::unique_ptr<Andersen> _andersen;
    std::vector<uint32_t> _locOfNode;
    std::vector<NodeIndex> _nodeOfLoc;
    mutable std::unordered_map<NodeIndex, llvm::SparseBitVector<>> _cache;
    llvm::DenseMap<const llvm::CallBase*, llvm::SparseBitVector<>> _handles;
};
