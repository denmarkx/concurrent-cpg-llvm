#pragma once

#include "llvm/IR/Instruction.h"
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
    virtual ~GraphNode() = default;
    virtual void postInit(const llvm::Value*) {};
    virtual bool isTerminator() const { return false; }

    void setNameAsDump();
    const std::string& getName() const;
    void setName(std::string name);

    const unsigned int getID() const;

    const NodeLabelType& getLabels() const;
    const NodePropertyMapType& getProperties() const;
    const NodeEdgeType& getEdges() const;
    const NodeType getNodeType() const;

    void addProperty(NodeProperty, StringType);
    void addProperties(NodePropertyMapType&&);

    const std::vector<GraphNode*>& getChildren() const;

    void addEdge(const GraphNode&, EdgeType, EdgePropertyMapType&&);
    void addEdge(const GraphNode&, EdgeType);
    void addEdge(const llvm::Value*, EdgeType, EdgePropertyMapType&&);
    void addEdge(const llvm::Value*, EdgeType);

    bool hasEdge(const GraphNode &end, EdgeType type) const;

    void rebind(const llvm::Value *v) { _value = v; }
    const llvm::Value* getValue() const { return _value; }

protected:
    void handleDebugLocation(const llvm::DebugLoc&);

private:
    void handleDebugMetadata();

protected:
    NodeManager* _nodeMgr;

    // Not necessarily child instructions, but for things like SwitchNode's Case node.
    std::vector<GraphNode*> _children;

private:
    const unsigned int _id;
    const llvm::Value *_value;
    const NodeType _nodeType = NodeType::UNKNOWN_NODE;

    std::string _name;
    NodeLabelType _labels;
    NodePropertyMapType _properties;
    NodeEdgeType _edges;
};
