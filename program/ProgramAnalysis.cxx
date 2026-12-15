#include "ProgramAnalysis.h"
#include "llvm/IR/Module.h"

void ProgramAnalysis::index(const llvm::Module &module) {
    m = &module;

    for (const llvm::Function &f : module) {
        if (f.isDeclaration()) continue;

        uint32_t functionId = _functions.size();
        FunctionInfo fInfo{
            &f, uint32_t(_instrs.size()), 0,
            uint32_t(_blocks.size()), 0
        };

        _func2Id[&f] = functionId;

        for (const llvm::BasicBlock &bb : f) {
            uint32_t blockId = _blocks.size();
            _block2Id[&bb] = blockId;

            BlockInfo bInfo{
                &bb, functionId,
                uint32_t(_instrs.size()), 0
            };

            for (const llvm::Instruction &instr : bb) {
                _instr2Id[&instr] = _instrs.size();
                _instrs.push_back(&instr);

                _blockOf.push_back(blockId);
                _functionOf.push_back(functionId);
            }

            bInfo.endInstr = _instrs.size() - 1;
            _blocks.push_back(bInfo);
        }

        fInfo.endInstr = _instrs.size();
        fInfo.endBlock = _blocks.size();
        _functions.push_back(fInfo);
    }
}

uint32_t ProgramAnalysis::getInstrId(const llvm::Instruction *inst) const {
    return _instr2Id.lookup(inst);
}


uint32_t ProgramAnalysis::getFuncId(const llvm::Function *f) const {
    return _func2Id.lookup(f);
}

const std::vector<FunctionInfo>& ProgramAnalysis::getFunctions() const {
    return _functions;
}

uint32_t ProgramAnalysis::getFunctionByInstrId(uint32_t instrId) const {
    return _functionOf[instrId];
}

const std::vector<const llvm::Instruction*>& ProgramAnalysis::getInstructions() const {
    return _instrs;
}
