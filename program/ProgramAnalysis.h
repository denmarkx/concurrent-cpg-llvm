#pragma once

#include "llvm/ADT/DenseMap.h"
#include "llvm/IR/Module.h"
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
};

class ProgramAnalysis {
public:
    void index(const llvm::Module&);

    uint32_t getInstrId(const llvm::Instruction *inst) const;
    uint32_t getFuncId(const llvm::Function *f) const;
    uint32_t getFunctionByInstrId(uint32_t instrId) const;

    const std::vector<FunctionInfo>& getFunctions() const;
    const std::vector<const llvm::Instruction*>& getInstructions() const;

public:
    const llvm::Module *m;

private:
    std::vector<FunctionInfo> _functions;
    std::vector<BlockInfo> _blocks;
    std::vector<const llvm::Instruction *> _instrs;
    std::vector<uint32_t> _functionOf; // instrId -> functionId

    llvm::DenseMap<const llvm::Instruction*, uint32_t> _instr2Id;
    llvm::DenseMap<const llvm::Function*, uint32_t> _func2Id;
};
