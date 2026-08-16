#pragma once

#include "graph/base/GraphInfo.h"
#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class PhiNode : public GraphNode {
public:
    PhiNode(const llvm::PHINode *inst, NodeManager *nodeMgr): 
        GraphNode(inst, nodeMgr, NodeType::PHI, inst->getName().str(), {"Phi"}) {}

    /*
     * This exists specifically for recursive instructions. As long as we actually register
     * the phi node first before moving onto its children, we should be fine.
    */
    void postInit(const llvm::PHINode *inst) {
        for (size_t i=0; i < inst->getNumIncomingValues(); i++) {
            GraphNode &candidateNode = _nodeMgr->getOrCreateNode(inst->getIncomingValue(i));
            const llvm::BasicBlock *incomingBlock = inst->getIncomingBlock(i);

            addEdge(candidateNode, EdgeType::PHI_CANDIDATE, {
                {EdgeProperty::PHI_BLOCK, incomingBlock->getName().str()}
            });
        }
    }
};
