#include "GraphNode.h"

GraphNode::GraphNode(
    const llvm::Value* value,
    NodeManager* nodeMgr,
    NodeType nodeType,
    std::string name,
    std::vector<std::string> labels
) :
    _id(nodeMgr->getNextID()),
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

void GraphNode::addEdge(const GraphNode *end, EdgeType type, EdgePropertyMapType&& properties) {
    _edges.push_back(GraphEdge { this->getID(), end->getID(), type, std::move(properties) });
}

void GraphNode::addEdge(const GraphNode *end, EdgeType type) {
    _edges.push_back(GraphEdge { this->getID(), end->getID(), type, {}});
}

inline const std::string& GraphNode::getName() const { return _name; }
const unsigned int GraphNode::getID() const { return _id; }
const NodeLabelType& GraphNode::getLabels() const { return _labels; }
const NodePropertyMapType& GraphNode::getProperties() const { return _properties; }
const NodeEdgeType& GraphNode::getEdges() const { return _edges; }
