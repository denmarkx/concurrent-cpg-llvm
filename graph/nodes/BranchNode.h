#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class BranchNode : public GraphNode {
public:
    BranchNode(const llvm::BranchInst *inst, NodeManager *nodeMgr) : _inst(inst),
        GraphNode(inst, nodeMgr, NodeType::BRANCH, inst->getName().str(), {"Branch"}) {}

    bool isConditional() const { return _inst->isConditional(); }
    bool isUnconditional() const { return _inst->isUnconditional(); }

private:
    const llvm::BranchInst *_inst = nullptr;
};
