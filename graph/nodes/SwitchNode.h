#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class SwitchNode : public GraphNode {
public:
    SwitchNode(const llvm::SwitchInst *inst, NodeManager *nodeMgr): 
        GraphNode(inst, nodeMgr, NodeType::SWITCH, inst->getName().str(), {"Switch"}) {
    }
};
