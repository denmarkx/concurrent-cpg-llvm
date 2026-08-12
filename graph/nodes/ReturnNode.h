#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class ReturnNode : public GraphNode {
public:
    ReturnNode(const llvm::ReturnInst *inst, NodeManager *nodeMgr) :
        GraphNode(inst, nodeMgr, NodeType::RETURN, "return", {"Return"}) {

        addEdge(inst->getReturnValue(), EdgeType::RETURN_VALUE);
    }
};
