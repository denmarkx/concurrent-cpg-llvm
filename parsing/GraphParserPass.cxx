#include "GraphParserPass.h"

#include "llvm/IR/BasicBlock.h"
#include "llvm/IR/GlobalAlias.h"
#include "llvm/IR/GlobalVariable.h"
#include "llvm/IR/Intrinsics.h"

#include "graph/base/GraphInfo.h"
#include "graph/nodes/BasicBlockNode.h"
#include "graph/nodes/FunctionNode.h"

bool GraphParserPass::runOnModule(llvm::Module &module) {
    for (const llvm::GlobalVariable &global : module.globals())
        _nodeMgr.getOrCreateNode(&global);

    for (const llvm::GlobalAlias &alias : module.aliases())
        _nodeMgr.getOrCreateNode(&alias);

    for (const llvm::Function& function : module) {
        // Ignore llvm.dbg.declare intrinsic:
        if (function.getIntrinsicID() == llvm::Intrinsic::dbg_declare) continue;

        FunctionNode &funcNode = _nodeMgr.getOrCreateNode<FunctionNode>(&function);
        
        for (const llvm::BasicBlock& block : function) {
            BasicBlockNode &blockNode = _nodeMgr.getOrCreateNode<BasicBlockNode>(&block);
            funcNode.insertBlock(&blockNode);

            for (const llvm::Instruction& instruction : block) {
                GraphNode *node = _nodeMgr.handleInstruction(instruction);
                if (!node) continue;

                blockNode.insertInstruction(node);

                if (node->getNodeType() == NodeType::RETURN) {
                    funcNode.setReturn(dynamic_cast<ReturnNode*>(node));
                }

                if (node->isTerminator())
                    funcNode.insertTerminator(node);
            }
        }

    }
    return false;
}

char GraphParserPass::ID = 0;
static llvm::RegisterPass<GraphParserPass> X("parse", "GraphParserPass", true, true);
