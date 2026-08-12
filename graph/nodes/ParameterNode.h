#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class ParameterNode : public GraphNode {
public:
    ParameterNode(const llvm::Argument *v, NodeManager *nodeMgr): 
        GraphNode(v, nodeMgr, NodeType::PARAMETER, v->getName().str(), {"Parameter"}) {
    }

    void setIndex(unsigned int index) {
        addProperty(NodeProperty::ARGUMENT_IDX, std::to_string(index));
    }
};
