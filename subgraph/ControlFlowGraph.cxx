#include "ControlFlowGraph.h"
#include "graph/nodes/FunctionNode.h"

bool ControlFlowGraph::runOnModule(llvm::Module&) {
    for (const FunctionNode *node :  _nodeMgr.getAllNodesOfType<FunctionNode>()) {
    }
    return false;
}

static llvm::RegisterPass<ControlFlowGraph> X("cfg", "ControlFlowGraph", true, true);
