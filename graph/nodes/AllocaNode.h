#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class AllocaNode : public GraphNode {
public:
    AllocaNode(const llvm::AllocaInst *inst, NodeManager *nodeMgr): 
        GraphNode(inst, nodeMgr, NodeType::ALLOCA, inst->getName().str(), {"Alloca"}) {

        addProperty(NodeProperty::ALLOCATED_TYPE, getLLVMString(inst->getAllocatedType()));
        addProperty(NodeProperty::TYPE, getLLVMString(inst->getType()));
    }
};
