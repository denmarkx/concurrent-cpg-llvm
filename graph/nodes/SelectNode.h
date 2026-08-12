#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class SelectNode : public GraphNode {
public:
    SelectNode(const llvm::SelectInst *inst, NodeManager *nodeMgr) :
        GraphNode(inst, nodeMgr, NodeType::SELECT, inst->getName().str(), {"Select"}) {}
};
