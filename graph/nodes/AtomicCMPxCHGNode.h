#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class AtomicCMPxCHGNode : public GraphNode {
public:
    AtomicCMPxCHGNode(const llvm::AtomicCmpXchgInst *inst, NodeManager *nodeMgr) :
        GraphNode(inst, nodeMgr, NodeType::CMPXCHG, inst->getName().str(), {"AtomicCMPxCHG"}) {

        addEdge(inst->getPointerOperand(), EdgeType::POINTER);
        addEdge(inst->getCompareOperand(), EdgeType::COMPARE);
        addEdge(inst->getNewValOperand(), EdgeType::NEW);

        addProperties({
            {NodeProperty::SUCCESS_ATOMIC_ORDERING, getLLVMString(inst->getSuccessOrdering())},
            {NodeProperty::FAILURE_ATOMIC_ORDERING, getLLVMString(inst->getFailureOrdering())},
            {NodeProperty::TYPE, getLLVMString(inst->getType())},
        });
    }
};
