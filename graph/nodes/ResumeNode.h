#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class ResumeNode : public GraphNode {
public:
    ResumeNode(const llvm::ResumeInst *inst, NodeManager *nodeMgr): 
        GraphNode(inst, nodeMgr, NodeType::RESUME, "resume", {"Resume"}) {

        _successor = &nodeMgr->getOrCreateNode(inst->getValue());
    }

    GraphNode* getSuccessor() {
        return _successor;
    }

private:
    GraphNode* _successor;
};
