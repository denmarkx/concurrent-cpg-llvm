#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class StoreNode : public GraphNode {
public:
    StoreNode(const llvm::StoreInst *inst, NodeManager *nodeMgr) :
        GraphNode(inst, nodeMgr, NodeType::STORE, "store", {"Store"}) {

        addEdge(inst->getValueOperand(), EdgeType::LHS);
        addEdge(inst->getPointerOperand(), EdgeType::RHS);

        addProperty(ATOMIC_ORDERING, getLLVMString(inst->getOrdering()));
    }
};
