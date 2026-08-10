#pragma once

#include "llvm/IR/Type.h"
#include "llvm/Support/AtomicOrdering.h"
#include "llvm/Support/raw_ostream.h"
#include <string_view>
#include <variant>

typedef std::variant<std::string, std::string_view> StringType;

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
    ATOMIC_ORDERING,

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
        case NodeProperty::ATOMIC_ORDERING: return "atomic_order";
        default: return "Unknown";
    }
};

constexpr std::string_view edge_property_string(EdgeProperty prop) {
    switch(prop) {
        default: return "Unknown";
    }
};

inline std::string getLLVMString(const llvm::Type* type) {
    std::string stream;
    llvm::raw_string_ostream os(stream);
    type->print(os);
    return stream;
}

inline const std::string_view getLLVMString(const llvm::AtomicOrdering order) {
    static std::string_view names[8] = {
        "not_atomic",
        "unordered",
        "monotonic",
        "consume",
        "acquire",
        "release",
        "acq_rel",
        "seq_cst"
    };
    return names[static_cast<unsigned int>(order)];
}

inline std::string_view toStringView(const StringType &string) {
    return std::visit([](const auto &str) -> std::string_view {
        return str;
    }, string);
}
