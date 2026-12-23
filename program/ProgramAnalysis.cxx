#include "ProgramAnalysis.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/Module.h"
#include "llvm/ADT/SCCIterator.h"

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

        // We mark if a block is in a cycle if its scc has more than 1 block or a self edge.
        for (auto it=llvm::scc_begin(&f); !it.isAtEnd(); ++it) {
            if (it.hasCycle()) {
                for (const llvm::BasicBlock *bb : *it)
                    _blocks[_block2Id.lookup(bb)].inCycle = true;
            }
        }
    }
}

uint32_t ProgramAnalysis::getInstrId(const llvm::Instruction *inst) const {
    auto it = _instr2Id.find(inst);
    return it == _instr2Id.end() ? ~0u : it->second;
}


uint32_t ProgramAnalysis::getFuncId(const llvm::Function *f) const {
    auto it = _func2Id.find(f);
    return it == _func2Id.end() ? ~0u : it->second;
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

const llvm::DominatorTree& ProgramAnalysis::getDomTree(uint32_t funcId) const {
    if (_domCache.empty())
        _domCache.resize(_functions.size());
    if (!_domCache[funcId])
        _domCache[funcId] = std::make_unique<llvm::DominatorTree>(const_cast<llvm::Function&>(*_functions[funcId].f));
    return *_domCache[funcId];
}

const llvm::PostDominatorTree& ProgramAnalysis::getPostDomTree(uint32_t funcId) const {
    if (_postDomCache.empty())
        _postDomCache.resize(_functions.size());
    if (!_postDomCache[funcId])
        _postDomCache[funcId] = std::make_unique<llvm::PostDominatorTree>(const_cast<llvm::Function&>(*_functions[funcId].f));
    return *_postDomCache[funcId];
}

bool ProgramAnalysis::isDomBackEdge(uint32_t fromInstId, uint32_t toInstId) const {
    if (getFunctionByInstrId(fromInstId) != getFunctionByInstrId(toInstId) || toInstId != _blocks[_blockOf[toInstId]].startInstr)
        return false;

    return getDomTree(_functionOf[toInstId]).dominates(
        _blocks[_blockOf[toInstId]].bb,
        _blocks[_blockOf[fromInstId]].bb
    );
}

const BlockInfo& ProgramAnalysis::getBlock(uint32_t blockId) const {
    return _blocks[blockId];
}

uint32_t ProgramAnalysis::getBlockFromInstr(uint32_t instrId) const {
    return _blockOf[instrId];
}

uint32_t ProgramAnalysis::getBlock(const llvm::BasicBlock *block) const {
    return _block2Id.lookup(block);
}

unsigned int ProgramAnalysis::getNumBlocks() const {
    return _blocks.size();
}

const llvm::SmallVector<uint32_t, 2> ProgramAnalysis::getReturns(uint32_t funcId) const {
    llvm::SmallVector<uint32_t, 2> out;
    const FunctionInfo &fi = _functions[funcId];
    for (uint32_t b = fi.startBlock; b < fi.endBlock; b++)
        if (llvm::isa<llvm::ReturnInst>(_instrs[_blocks[b].endInstr]))
            out.push_back(_blocks[b].endInstr);
    return out;
}
