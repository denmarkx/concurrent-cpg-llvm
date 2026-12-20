#pragma once

#include "llvm/ADT/DenseMap.h"
#include "llvm/IR/CFG.h"
#include "llvm/IR/Dominators.h"
#include "llvm/IR/Module.h"
#include "llvm/Analysis/PostDominators.h"
#include <llvm/IR/Instruction.h>
#include <cstdint>

struct FunctionInfo {
    const llvm::Function *f;
    uint32_t startInstr;
    uint32_t endInstr;
    uint32_t startBlock;
    uint32_t endBlock;
};

struct BlockInfo {
    const llvm::BasicBlock *bb;
    uint32_t functionId;
    uint32_t startInstr;
    uint32_t endInstr;
    bool inCycle = false;
};

class ProgramAnalysis {
public:
    void index(const llvm::Module&);

    uint32_t getInstrId(const llvm::Instruction *inst) const;
    uint32_t getFuncId(const llvm::Function *f) const;
    uint32_t getFunctionByInstrId(uint32_t instrId) const;
    uint32_t getBlock(const llvm::BasicBlock*) const;
    uint32_t getBlockFromInstr(uint32_t instrId) const;

    unsigned int getNumBlocks() const;

    const BlockInfo &getBlock(uint32_t blockId) const;
    const std::vector<FunctionInfo>& getFunctions() const;
    const std::vector<const llvm::Instruction*>& getInstructions() const;
    const llvm::SmallVector<uint32_t, 2> getReturns(uint32_t funcId) const;

    const llvm::DominatorTree &getDomTree(uint32_t funcId) const;
    const llvm::PostDominatorTree &getPostDomTree(uint32_t funcId) const;
    bool isDomBackEdge(uint32_t fromInstId, uint32_t toInstId) const;

    template <class F> 
    void forEachSuccessor(uint32_t i, F f) const;

public:
    const llvm::Module *m;

private:
    std::vector<FunctionInfo> _functions;
    std::vector<BlockInfo> _blocks;
    std::vector<const llvm::Instruction *> _instrs;

    std::vector<uint32_t> _functionOf; // instrId -> functionId
    std::vector<uint32_t> _blockOf; // instrId -> blockId

    llvm::DenseMap<const llvm::Instruction*, uint32_t> _instr2Id;
    llvm::DenseMap<const llvm::Function*, uint32_t> _func2Id;
    llvm::DenseMap<const llvm::BasicBlock*, uint32_t> _block2Id;

    mutable std::vector<std::unique_ptr<llvm::DominatorTree>> _domCache;
    mutable std::vector<std::unique_ptr<llvm::PostDominatorTree>> _postDomCache;
};

template <class F> void ProgramAnalysis::forEachSuccessor(uint32_t i, F f) const {
    const BlockInfo &block = _blocks[_blockOf[i]];
    if (i != block.endInstr) {
        f(i+1);
        return;
    }

    const llvm::Instruction *t = _instrs[i];
    for (const llvm::BasicBlock *bb : llvm::successors(t->getParent()))
        f(_blocks[_block2Id.lookup(bb)].startInstr);
}