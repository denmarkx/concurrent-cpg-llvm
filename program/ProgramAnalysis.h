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

public:
    const llvm::Module *m;

private:
    std::vector<FunctionInfo> _functions;
    std::vector<BlockInfo> _blocks;
    std::vector<const llvm::Instruction *> _instrs;

    llvm::DenseMap<const llvm::Instruction*, uint32_t> _instr2Id;
};
