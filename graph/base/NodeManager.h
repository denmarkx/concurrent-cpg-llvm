#pragma once

struct GraphNode;

#include <vector>

class NodeManager {
public:
    void registerNode(const GraphNode*);

private:
    std::vector<const GraphNode*> _nodes;
};
