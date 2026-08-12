#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class InsertValueNode : public GraphNode {
public:
    InsertValueNode(const llvm::InsertValueInst *inst, NodeManager *nodeMgr) :
        GraphNode(inst, nodeMgr, NodeType::INSERT_VALUE, inst->getName().str(), {"InsertValue"}) {}
};
