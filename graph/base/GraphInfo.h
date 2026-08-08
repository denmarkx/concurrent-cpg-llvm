#pragma once

#include <string_view>

enum NodeType {
    UNDEFINED,
    FUNCTION,
    BASIC_BLOCK,
    ALLOCA,
};

enum NodeProperty {
    // General:
    TYPE,
    RETURN_TYPE,
};

constexpr std::string_view node_property_string(NodeProperty prop) {
    switch(prop) {
        case NodeProperty::TYPE: return "type";
        case NodeProperty::RETURN_TYPE: return "return_type";
        default: return "Unknown";
    }
};
