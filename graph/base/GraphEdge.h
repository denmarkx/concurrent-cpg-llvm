#pragma once

#include "graph/base/GraphInfo.h"
#include "graph/base/NodeManager.h"

typedef std::unordered_map<EdgeProperty, std::string> EdgePropertyMapType;

struct GraphEdge {
    const unsigned int start;
    const unsigned int end;
    const EdgeType type;
    const EdgePropertyMapType properties;

    GraphEdge() = delete;
    GraphEdge(
        const unsigned int _start,
        const unsigned int _end,
        const EdgeType _type,
        const EdgePropertyMapType _properties = {}
    ) : 
        start(_start),
        end(_end),
        type(_type),
        properties(_properties)
    {}
};
