#pragma once

#include "llvm/IR/Value.h"

#include "graph/base/GraphInfo.h"
#include "graph/base/NodeManager.h"

#include <unordered_map>
#include <string>
#include <vector>

typedef std::unordered_map<NodeProperty, std::string> NodePropertyMapType;
typedef std::vector<std::string> NodeLabelType;

class GraphNode {
public:
    GraphNode(
        const llvm::Value* value,
        const NodeManager* nodeMgr,
        NodeType nodeType,
        std::string name,
        std::vector<std::string> labels
    );

    inline const std::string& getName() const;
    const NodeLabelType& getLabels() const;
    const NodePropertyMapType& getProperties() const;

protected:
    void addProperty(NodeProperty, std::string);
    void addProperties(NodePropertyMapType&&);

private:
    const llvm::Value *_value;
    const NodeManager* _nodeMgr;
    const NodeType _nodeType = NodeType::UNDEFINED;

    std::string _name;
    NodeLabelType _labels;
    NodePropertyMapType _properties;
};
