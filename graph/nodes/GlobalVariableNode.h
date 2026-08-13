#pragma once

#include "graph/base/GraphNode.h"
#include "llvm/IR/GlobalVariable.h"

class GlobalVariableNode : public GraphNode {
public:
    GlobalVariableNode(const llvm::GlobalVariable *inst, NodeManager *nodeMgr) :
        GraphNode(inst, nodeMgr, NodeType::GLOBAL_VARIABLE, inst->getName().str(), {"GlobalVariable"}) {
    }
};
