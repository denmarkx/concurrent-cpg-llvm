#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class FenceNode : public GraphNode {
public:
    FenceNode(const llvm::FenceInst *inst, NodeManager *nodeMgr) :
        GraphNode(inst, nodeMgr, NodeType::FENCE, "fence", {"Fence"}) {
    
        addProperty(NodeProperty::ATOMIC_ORDERING, getLLVMString(inst->getOrdering()));
    }
};
