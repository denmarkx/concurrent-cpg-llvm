#pragma once

#include "llvm/IR/Type.h"
#include "llvm/Support/raw_ostream.h"
#include <string_view>

enum NodeType {
    UNDEFINED_NODE,
    FUNCTION,
    BASIC_BLOCK,
    ALLOCA,
    STORE,
    CONSTANT_INT,
};

enum EdgeType {
    UNDEFINED_EDGE,
    LHS,
    RHS,
};

enum NodeProperty {
    // General:
    TYPE,
    RETURN_TYPE,

    // Allocas:
    ALLOCATED_TYPE,
};

enum EdgeProperty {};

constexpr std::string_view edge_type_string(EdgeType type) {
    switch(type) {
        case EdgeType::LHS: return "LHS";
        case EdgeType::RHS: return "RHS";
        default: return "Unknown";
    }
};

constexpr std::string_view node_property_string(NodeProperty prop) {
    switch(prop) {
        case NodeProperty::TYPE: return "type";
        case NodeProperty::RETURN_TYPE: return "return_type";
        case NodeProperty::ALLOCATED_TYPE: return "allocated_type";
        default: return "Unknown";
    }
};

constexpr std::string_view edge_property_string(EdgeProperty prop) {
    switch(prop) {
        default: return "Unknown";
    }
};

inline const std::string getLLVMString(const llvm::Type* type) {
    std::string stream;
    llvm::raw_string_ostream os(stream);
    type->print(os);
    return stream;
}
