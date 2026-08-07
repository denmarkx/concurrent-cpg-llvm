#include "GraphParserPass.h"

#include "llvm/IR/BasicBlock.h"

#include "graph/nodes/BasicBlockNode.h"
#include "graph/nodes/FunctionNode.h"

bool GraphParserPass::runOnModule(llvm::Module &module) {
    NodeManager *nodeMgr = new NodeManager();

    for (const llvm::Function& function : module) {
        nodeMgr->createNode<FunctionNode, llvm::Function>(function);
        
        for (const llvm::BasicBlock& block : function) {
            nodeMgr->createNode<BasicBlockNode, llvm::BasicBlock>(block);

            for (const llvm::Instruction& instruction : block)
                nodeMgr->handleInstruction(instruction);
        }

    }
    return false;
}

char GraphParserPass::ID = 0;
static llvm::RegisterPass<GraphParserPass> X("parse", "GraphParserPass", true, true);
