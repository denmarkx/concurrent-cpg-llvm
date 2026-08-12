#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class FunctionNode : public GraphNode {
public:
    FunctionNode(const llvm::Function *f, NodeManager *nodeMgr) :
        GraphNode(f, nodeMgr, NodeType::FUNCTION, f->getName().str(), {"Function"}) {}
};
