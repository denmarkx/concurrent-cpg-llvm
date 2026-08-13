#include "GraphParserPass.h"

#include "llvm/IR/BasicBlock.h"
#include "llvm/IR/GlobalVariable.h"

#include "graph/base/GraphInfo.h"
#include "graph/nodes/BasicBlockNode.h"
#include "graph/nodes/FunctionNode.h"
#include "graph/nodes/GlobalVariableNode.h"
#include "parsing/Neo4jBuilder.h"

bool GraphParserPass::runOnModule(llvm::Module &module) {
    NodeManager *nodeMgr = new NodeManager();

    for (const llvm::GlobalVariable &global : module.globals()) {
        nodeMgr->createNode<GlobalVariableNode, llvm::GlobalVariable>(global);
    }

    for (const llvm::Function& function : module) {
        FunctionNode *funcNode = nodeMgr->createNode<FunctionNode, llvm::Function>(function);
        
        for (const llvm::BasicBlock& block : function) {
            BasicBlockNode *blockNode = nodeMgr->createNode<BasicBlockNode, llvm::BasicBlock>(block);
            funcNode->insertBlock(blockNode);

            for (const llvm::Instruction& instruction : block) {
                GraphNode *node = nodeMgr->handleInstruction(instruction);
                if (!node) continue;

                if (node->getNodeType() == NodeType::RETURN) {
                    funcNode->setReturn(dynamic_cast<ReturnNode*>(node));
                }
            }
        }

    }

    // TODO: this technically doesnt belong here
    Neo4jBuilder neo4jBuilder = Neo4jBuilder("neo4j", "00000000");
    neo4jBuilder.persist(*nodeMgr);
    return false;
}

char GraphParserPass::ID = 0;
static llvm::RegisterPass<GraphParserPass> X("parse", "GraphParserPass", true, true);
