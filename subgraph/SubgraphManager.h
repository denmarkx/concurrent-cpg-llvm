#pragma once

#include "graph/base/GraphNode.h"
#include <unordered_map>
#include <vector>

enum SubgraphType {
    CONTROL_FLOW,
};

class SubgraphManager {
public:
    void addEdge(SubgraphType type, const GraphEdge *edge) {
        _edges[type].push_back(edge);
    };

    std::vector<const GraphEdge*>& getAllEdgesOfType(SubgraphType type) {
        return _edges[type];
    }

private:
    std::unordered_map<SubgraphType, std::vector<const GraphEdge*>> _edges;
};
