#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class BasicBlockNode : public GraphNode {
public:
    BasicBlockNode(const llvm::BasicBlock *bb, NodeManager *nodeMgr) :
        GraphNode(bb, nodeMgr, NodeType::BASIC_BLOCK, bb->getName().str(), {"BasicBlock"}) {}
};
