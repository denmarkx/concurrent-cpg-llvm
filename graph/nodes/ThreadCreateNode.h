#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class ThreadCreateNode : public GraphNode {
public:
    ThreadCreateNode(const llvm::CallBase *inst, NodeManager *nodeMgr) :
        GraphNode(inst, nodeMgr, NodeType::THREAD_CREATE, inst->getName().str(), {"ThreadCreate"}) {
    }
};
