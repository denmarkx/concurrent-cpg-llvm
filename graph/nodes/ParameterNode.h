#pragma once

#include "graph/base/GraphInfo.h"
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

    void setArgument(const GraphNode *node) {
        addEdge(*node, EdgeType::CONNECTION);
        _argument = node;
    }

private:
    const GraphNode *_argument = nullptr;
};
