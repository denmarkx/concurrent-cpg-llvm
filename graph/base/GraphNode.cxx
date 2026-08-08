#include "GraphNode.h"

GraphNode::GraphNode(
    const llvm::Value* value,
    const NodeManager* nodeMgr,
    NodeType nodeType,
    std::string name,
    std::vector<std::string> labels
) :
    _value(value),
    _nodeMgr(nodeMgr),
    _nodeType(nodeType),
    _name(std::move(name)),
    _labels(std::move(labels))
{}

inline const std::string& GraphNode::getName() const { return _name; }
const std::vector<std::string>& GraphNode::getLabels() const { return _labels; }
