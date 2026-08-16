#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class LandingPadNode : public GraphNode {
public:
    LandingPadNode(const llvm::LandingPadInst *inst, NodeManager *nodeMgr): 
        GraphNode(inst, nodeMgr, NodeType::LANDING_PAD, "landing pad", {"LandingPad"}) {

        if (inst->isCleanup())
            addProperty(NodeProperty::LANDING_FLAG, std::string_view("cleanup"));
    }
};
