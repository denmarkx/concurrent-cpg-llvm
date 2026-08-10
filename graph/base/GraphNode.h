#pragma once

#include "llvm/IR/Value.h"

#include "graph/base/GraphInfo.h"
#include "graph/base/GraphEdge.h"
#include "graph/base/NodeManager.h"

#include <unordered_map>
#include <string>
#include <vector>

struct GraphEdge;

typedef std::unordered_map<NodeProperty, StringType> NodePropertyMapType;
typedef std::vector<std::string_view> NodeLabelType;
typedef std::vector<GraphEdge> NodeEdgeType;

class GraphNode {
public:
    GraphNode(
        const llvm::Value* value,
        NodeManager* nodeMgr,
        NodeType nodeType,
        std::string name,
        std::vector<std::string_view> labels
    );

    const std::string& getName() const;
    const unsigned int getID() const;

    const NodeLabelType& getLabels() const;
    const NodePropertyMapType& getProperties() const;
    const NodeEdgeType& getEdges() const;

protected:
    void addProperty(NodeProperty, StringType);
    void addProperties(NodePropertyMapType&&);

    void addEdge(const GraphNode&, EdgeType, EdgePropertyMapType&&);
    void addEdge(const GraphNode&, EdgeType);
    void addEdge(const llvm::Value*, EdgeType, EdgePropertyMapType&&);
    void addEdge(const llvm::Value*, EdgeType);

private:
    const unsigned int _id;
    const llvm::Value *_value;
    NodeManager* _nodeMgr;
    const NodeType _nodeType = NodeType::UNDEFINED_NODE;

    std::string _name;
    NodeLabelType _labels;
    NodePropertyMapType _properties;
    NodeEdgeType _edges;
};
