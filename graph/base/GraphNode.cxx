#include "GraphNode.h"

GraphNode::GraphNode(
    const llvm::Value* value,
    NodeType nodeType,
    std::string name,
    std::vector<std::string> labels
) :
    _value(value),
    _nodeType(nodeType),
    _name(std::move(name)),
    _labels(std::move(labels))
{}
