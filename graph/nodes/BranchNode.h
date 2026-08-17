#pragma once

#include "graph/base/GraphNode.h"
#include "graph/nodes/BasicBlockNode.h"

#include <llvm/ADT/SmallVector.h>
#include <llvm/IR/Instructions.h>

class BranchNode : public GraphNode {
public:
    BranchNode(const llvm::BranchInst *inst, NodeManager *nodeMgr) : _inst(inst),
        GraphNode(inst, nodeMgr, NodeType::BRANCH, inst->getName().str(), {"Branch"}) {

        if (isConditional())
            addEdge(inst->getCondition(), EdgeType::CONDITION);

        // Cond. has two successors, uncond has 1:
        for (const auto &successor : inst->successors()) {
            BasicBlockNode &blockNode = nodeMgr->getOrCreateNode<BasicBlockNode>(successor);
            _successors.push_back(&blockNode);
        }

    }

    bool isConditional() const { return _inst->isConditional(); }
    bool isUnconditional() const { return _inst->isUnconditional(); }
    const llvm::SmallVector<BasicBlockNode*, 2>& getSuccessors() const { return _successors; }

private:
    const llvm::BranchInst *_inst = nullptr;
    llvm::SmallVector<BasicBlockNode*, 2> _successors;
};
