#pragma once

#include <string_view>

enum NodeType {
    UNDEFINED_NODE,
    FUNCTION,
    BASIC_BLOCK,
    ALLOCA,
};

enum EdgeType {
    UNDEFINED_EDGE,
    TEST,
};

enum NodeProperty {
    // General:
    TYPE,
    RETURN_TYPE,
};

enum EdgeProperty {};

constexpr std::string_view edge_type_string(EdgeType type) {
    switch(type) {
        case EdgeType::TEST: return "TEST";
        default: return "Unknown";
    }
};

constexpr std::string_view node_property_string(NodeProperty prop) {
    switch(prop) {
        case NodeProperty::TYPE: return "type";
        case NodeProperty::RETURN_TYPE: return "return_type";
        default: return "Unknown";
    }
};

constexpr std::string_view edge_property_string(EdgeProperty prop) {
    switch(prop) {
        default: return "Unknown";
    }
};
