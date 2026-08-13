#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class NullNode : public GraphNode {
public:
    NullNode(const llvm::Value *inst, NodeManager *nodeMgr): 
        GraphNode(inst, nodeMgr, NodeType::NULL_VALUE, inst->getName().str(), {"Null"}) {}
};
