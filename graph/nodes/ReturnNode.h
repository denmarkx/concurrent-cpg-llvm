#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class ReturnNode : public GraphNode {
public:
    ReturnNode(const llvm::ReturnInst *inst, NodeManager *nodeMgr) :
        GraphNode(inst, nodeMgr, NodeType::RETURN, "", {"Return"}) {

        if (inst->getReturnValue()) // non-void
            addEdge(inst->getReturnValue(), EdgeType::RETURN_VALUE);
    }
    
    bool isTerminator() const { return true; }
};
