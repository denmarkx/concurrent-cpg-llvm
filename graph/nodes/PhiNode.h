#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class PhiNode : public GraphNode {
public:
    PhiNode(const llvm::PHINode *inst, NodeManager *nodeMgr): 
        GraphNode(inst, nodeMgr, NodeType::PHI, inst->getName().str(), {"Phi"}) {
    }
};
