#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class BasicBlockNode : public GraphNode {
public:
    BasicBlockNode(const llvm::BasicBlock *bb, NodeManager *nodeMgr) :
        GraphNode(bb, nodeMgr, NodeType::BASIC_BLOCK,
            bb->getName().empty() ? "entry" : bb->getName().str(),
            {"BasicBlock"}) {}

    /*
     * Returns vector of all instructions in this block in the order they were evaluated.
    */
    const std::vector<const GraphNode*>& getInstructions() const {
        return _instructions;
    }

    void insertInstruction(const GraphNode* node) {
        _instructions.push_back(node);
    }

private:
    std::vector<const GraphNode*> _instructions;
};
