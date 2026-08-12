#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class CastNode : public GraphNode {
public:
    CastNode(const llvm::CastInst *inst, NodeManager *nodeMgr) :
        GraphNode(inst, nodeMgr, NodeType::CAST, inst->getName().str(), {"Cast"}) {}
};
