#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class AtomicRMWNode : public GraphNode {
public:
    AtomicRMWNode(const llvm::AtomicRMWInst *inst, NodeManager *nodeMgr) :
        GraphNode(inst, nodeMgr, NodeType::RMW, inst->getName().str(), {"AtomicRMW"}) {
        
        addEdge(inst->getPointerOperand(), EdgeType::LHS);
        addEdge(inst->getValOperand(), EdgeType::RHS);

        addProperties({
            {NodeProperty::ATOMIC_ORDERING, getLLVMString(inst->getOrdering())},
            {NodeProperty::TYPE, getLLVMString(inst->getType())},
            {NodeProperty::BIN_OPERATION, inst->getOperationName(inst->getOperation())}
        });
    }
};
