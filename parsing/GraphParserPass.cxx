#include "GraphParserPass.h"

#include "graph/base/NodeManager.h"
#include "graph/nodes/FunctionNode.h"

bool GraphParserPass::runOnModule(llvm::Module &module) {
    NodeManager *nodeMgr = new NodeManager();

    for (const llvm::Function& function : module) {
        FunctionNode *node = new FunctionNode(&function, nodeMgr);
        nodeMgr->registerNode(node);
    }
    return false;
}

char GraphParserPass::ID = 0;
static llvm::RegisterPass<GraphParserPass> X("parse", "GraphParserPass", true, true);
