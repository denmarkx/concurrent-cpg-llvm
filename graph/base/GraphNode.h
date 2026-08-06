#pragma once

#include "llvm/IR/Value.h"

#include "graph/base/NodeTypes.h"

#include <string>
#include <vector>

class GraphNode {
public:
    GraphNode(
        const llvm::Value* value,
        NodeType nodeType,
        std::string name,
        std::vector<std::string> labels
    );

private:
    const llvm::Value *_value;
    const NodeType _nodeType = NodeType::UNDEFINED;
    std::string _name;
    std::vector<std::string> _labels;
};
