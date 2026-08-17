#pragma once

#include "graph/nodes/CallBaseNode.h"

#include <llvm/IR/Instructions.h>

class CallNode : public CallBaseNode {
public:
    CallNode(const llvm::CallInst *inst, NodeManager *nodeMgr) :
        CallBaseNode(inst, nodeMgr, NodeType::CALL, {"Call"}) {
    }
};
