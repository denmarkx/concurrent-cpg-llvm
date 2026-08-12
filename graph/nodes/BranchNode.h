#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class BranchNode : public GraphNode {
public:
    BranchNode(const llvm::BranchInst *inst, NodeManager *nodeMgr) :
        GraphNode(inst, nodeMgr, NodeType::BRANCH, inst->getName().str(), {"Branch"}) {}
};
