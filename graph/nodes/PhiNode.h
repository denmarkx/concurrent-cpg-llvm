#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class PhiNode : public GraphNode {
public:
    PhiNode(const llvm::PHINode *inst, NodeManager *nodeMgr): 
        GraphNode(inst, nodeMgr, NodeType::PHI, inst->getName().str(), {"Phi"}) {

        for (size_t i=0; i < inst->getNumIncomingValues(); i++) {
            const llvm::Value *incomingValue = inst->getIncomingValue(i);
            const llvm::BasicBlock *incomingBlock = inst->getIncomingBlock(i);

        }
    }
};
