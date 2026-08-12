#pragma once

#include "graph/nodes/CallBaseNode.h"

#include <llvm/IR/Instructions.h>

class InvokeNode : public CallBaseNode {
public:
    InvokeNode(const llvm::InvokeInst *inst, NodeManager *nodeMgr) :
        CallBaseNode(inst, nodeMgr, {"Call", "Invoke"}) {
    }
};
