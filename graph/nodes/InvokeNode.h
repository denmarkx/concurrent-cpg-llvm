#pragma once

#include "graph/nodes/BasicBlockNode.h"
#include "graph/nodes/CallBaseNode.h"

#include <llvm/IR/Instructions.h>

class InvokeNode : public CallBaseNode {
public:
    InvokeNode(const llvm::InvokeInst *inst, NodeManager *nodeMgr) : _inst(inst),
        CallBaseNode(inst, nodeMgr, NodeType::INVOKE, {"Call", "Invoke"}) {
    }

    const BasicBlockNode& getUnwindNode() const {
        return _nodeMgr->getOrCreateNode<BasicBlockNode>(_inst->getUnwindDest());
    }

    const BasicBlockNode& getNormalNode() const {
        return _nodeMgr->getOrCreateNode<BasicBlockNode>(_inst->getNormalDest());
    }

private:
    const llvm::InvokeInst *_inst = nullptr;
};
