#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class NullNode : public GraphNode {
public:
    NullNode(const llvm::Value *inst, NodeManager *nodeMgr): 
        GraphNode(inst, nodeMgr, NodeType::NULL_VALUE, "null", {"Null"}) {}
};

class UndefNode : public GraphNode {
public:
    UndefNode(const llvm::Value *inst, NodeManager *nodeMgr): 
        GraphNode(inst, nodeMgr, NodeType::UNDEF, "undef", {"Undefined"}) {}
};
