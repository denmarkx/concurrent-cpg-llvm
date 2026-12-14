#include "ProgramAnalysis.h"
#include "llvm/IR/Module.h"

void ProgramAnalysis::index(const llvm::Module &module) {
    for (const llvm::Function &f : module) {
        if (f.isDeclaration()) continue;

        uint32_t functionId = _functions.size();
        FunctionInfo fInfo{
            &f, uint32_t(_instrs.size()), 0,
            uint32_t(_blocks.size()), 0
        };

        for (const llvm::BasicBlock &bb : f) {
            uint32_t blockId = _blocks.size();
            BlockInfo bInfo{
                &bb, functionId,
                uint32_t(_instrs.size()), 0
            };

            for (const llvm::Instruction &instr : bb) {
                _instrs.push_back(&instr);
            }

            bInfo.endInstr = _instrs.size() - 1;
            _blocks.push_back(bInfo);
        }

        fInfo.endInstr = _instrs.size();
        fInfo.endBlock = _blocks.size();
    }
}