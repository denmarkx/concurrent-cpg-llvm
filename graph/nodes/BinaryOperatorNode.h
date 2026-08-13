#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class BinaryOperatorNode : public GraphNode {
public:
    BinaryOperatorNode(const llvm::BinaryOperator *inst, NodeManager *nodeMgr): 
        GraphNode(inst, nodeMgr, NodeType::BINARY_OP, inst->getName().str(), {"BinaryOperator"}) {
    }
};
