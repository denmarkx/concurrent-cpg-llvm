#pragma once

#include "graph/nodes/CallBaseNode.h"

#include <llvm/IR/Instructions.h>

class CallBrNode : public CallBaseNode {
public:
    CallBrNode(const llvm::CallBrInst *inst, NodeManager *nodeMgr) :
        CallBaseNode(inst, nodeMgr, NodeType::UNKNOWN_NODE, {"Call"}) {
    }
};
