#pragma once

#include "llvm/IR/Value.h"

#include "graph/base/NodeTypes.h"
#include "graph/base/NodeManager.h"

#include <string>
#include <vector>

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
    const std::vector<std::string>& getLabels() const;

private:
    const llvm::Value *_value;
    const NodeManager* _nodeMgr;
    const NodeType _nodeType = NodeType::UNDEFINED;
    std::string _name;
    std::vector<std::string> _labels;
};
