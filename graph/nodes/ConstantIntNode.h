#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>
#include <llvm/IR/Constants.h>

class ConstantIntNode : public GraphNode {
public:
    ConstantIntNode(const llvm::ConstantInt *v, NodeManager *nodeMgr) :
        GraphNode(v, nodeMgr, NodeType::CONSTANT_INT, v->getName().str(), {"ConstantInt"}) {}
};
