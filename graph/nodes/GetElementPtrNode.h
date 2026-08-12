#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class GetElementPtrNode : public GraphNode {
public:
    GetElementPtrNode(const llvm::GetElementPtrInst *inst, NodeManager *nodeMgr) :
        GraphNode(inst, nodeMgr, NodeType::GEP, inst->getName().str(), {"GetElementPtr"}) {
    }
};
