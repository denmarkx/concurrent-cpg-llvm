#include "GraphNode.h"

GraphNode::GraphNode(
    const llvm::Value* value,
    NodeManager* nodeMgr,
    NodeType nodeType,
    std::string name,
    std::vector<std::string_view> labels
) :
    _id(nodeMgr->getNextID()),
    _value(value),
    _nodeMgr(nodeMgr),
    _nodeType(nodeType),
    _name(std::move(name)),
    _labels(std::move(labels))
{}

void GraphNode::setNameAsDump() {
    if (!_value) return;

    std::string stream;
    llvm::raw_string_ostream os(stream);
    _value->print(os);

    _name = os.str();
}

void GraphNode::addProperty(NodeProperty propId, StringType value) {
    _properties[propId] = std::move(value);
}

void GraphNode::addProperties(NodePropertyMapType&& properties) {
    _properties.merge(std::move(properties));
}

void GraphNode::addEdge(const GraphNode& end, EdgeType type, EdgePropertyMapType&& properties) {
    _edges.push_back(GraphEdge { this->getID(), end.getID(), type, std::move(properties) });
}

void GraphNode::addEdge(const GraphNode& end, EdgeType type) {
    _edges.push_back(GraphEdge { this->getID(), end.getID(), type, {}});
}

void GraphNode::addEdge(const llvm::Value* end, EdgeType type, EdgePropertyMapType&& properties) {
    GraphNode &endNode = _nodeMgr->getOrCreateNode(end);
    addEdge(endNode, type, std::move(properties));
}

void GraphNode::addEdge(const llvm::Value* end, EdgeType type) {
    GraphNode &endNode = _nodeMgr->getOrCreateNode(end);
    addEdge(endNode, type);
}

const std::string& GraphNode::getName() const { return _name; }
const unsigned int GraphNode::getID() const { return _id; }
const NodeLabelType& GraphNode::getLabels() const { return _labels; }
const NodePropertyMapType& GraphNode::getProperties() const { return _properties; }
const NodeEdgeType& GraphNode::getEdges() const { return _edges; }
const NodeType GraphNode::getNodeType() const { return _nodeType; }
const std::vector<GraphNode*>& GraphNode::getChildren() const { return _children; }
