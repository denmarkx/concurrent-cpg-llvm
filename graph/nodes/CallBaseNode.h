#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class CallBaseNode : public GraphNode {
public:
    CallBaseNode(const llvm::CallBase *inst, NodeManager *nodeMgr, std::vector<std::string_view> labels) :
        GraphNode(inst, nodeMgr, NodeType::CALL, "", labels) {}

    virtual ~CallBaseNode() = default;
};
