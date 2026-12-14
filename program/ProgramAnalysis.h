#pragma once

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

private:
    std::vector<FunctionInfo> _functions;
    std::vector<BlockInfo> _blocks;
    std::vector<const llvm::Instruction *> _instrs;
};
