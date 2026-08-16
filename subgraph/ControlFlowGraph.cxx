#include "ControlFlowGraph.h"

bool ControlFlowGraph::runOnModule(llvm::Module&) {
    return false;
}

static llvm::RegisterPass<ControlFlowGraph> X("cfg", "ControlFlowGraph", true, true);
