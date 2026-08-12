#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class LoadNode : public GraphNode {
public:
    LoadNode(const llvm::LoadInst *inst, NodeManager *nodeMgr) :
        GraphNode(inst, nodeMgr, NodeType::LOAD, "todo", {"Load"}) {

        addEdge(inst->getPointerOperand(), EdgeType::LOAD_FROM);
        addProperty(ATOMIC_ORDERING, getLLVMString(inst->getOrdering()));
    }
};
