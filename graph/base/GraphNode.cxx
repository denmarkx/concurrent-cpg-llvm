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

void GraphNode::addProperty(NodeProperty propId, std::string value) {
    _properties[propId] = value;
}

void GraphNode::addProperties(NodePropertyMapType&& properties) {
    _properties.merge(std::move(properties));
}

inline const std::string& GraphNode::getName() const { return _name; }
const NodeLabelType& GraphNode::getLabels() const { return _labels; }
const NodePropertyMapType& GraphNode::getProperties() const { return _properties; }
