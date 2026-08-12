#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class CompareNode : public GraphNode {
public:
    CompareNode(const llvm::CmpInst *inst, NodeManager *nodeMgr) :
        GraphNode(inst, nodeMgr, NodeType::CMP, inst->getName().str(), {"Compare"}) {}
};
