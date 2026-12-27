#pragma once

#include "llvm/ADT/StringRef.h"
#include "llvm/IR/InstrTypes.h"
#include "llvm/IR/Metadata.h"
#include "llvm/Support/AtomicOrdering.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/IR/Value.h"
#include "llvm/IR/Type.h"

#include <algorithm>
#include <string>
#include <string_view>
#include <unordered_map>
#include <variant>

typedef std::variant<std::string, std::string_view> StringType;

enum NodeType {
    UNKNOWN_NODE,
    FUNCTION,
    BASIC_BLOCK,
    ALLOCA,
    STORE,
    LOAD,
    GEP,
    FENCE,
    CMPXCHG,
    RMW,
    CONSTANT_INT,
    RETURN,
    BRANCH,
    SWITCH,
    SWITCH_CASE,
    CALL,
    INVOKE,
    PHI,
    CAST,
    CMP,
    EXTRACT_VALUE,
    INSERT_VALUE,
    SELECT,
    PARAMETER,
    GLOBAL_VARIABLE,
    GLOBAL_ALIAS,
    NULL_VALUE,
    BINARY_OP,
    UNDEF,
    LANDING_PAD,
    CONSTANT_EXPR,
    RESUME,
    THREAD_CREATE,
    MUTEX_LOCK
};

enum EdgeType {
    UNDEFINED_EDGE,
    LHS,
    RHS,
    LOAD_FROM,
    POINTER,
    SOURCE,
    RETURN_VALUE,

    // cmpxchg:
    COMPARE,
    NEW,

    // Call/Invoke/Fn:
    CALLS,
    ARGUMENT,
    RETURNS,
    PARAMETER_OF,
    ARGUMENT_TO,

    // Conditional branch:
    CONDITION,

    // Phi:
    PHI_CANDIDATE,

    // insertvalue:
    AGGREGATE,
    VALUE,

    // select
    TRUE_PATH,
    FALSE_PATH,

    // switch
    CASE,
    CASE_CONDITION,
    CASE_SUCCESSOR,
    CASE_DEFAULT_SUCCESSOR,

    // Global alias
    ALIAS_OF,

    // CFG
    CFG,
    IN_BLOCK,
    IN_FUNCTION
};

enum NodeProperty {
    // General:
    TYPE,
    RETURN_TYPE,
    ATOMIC_ORDERING,

    // Allocas:
    ALLOCATED_TYPE,

    // AtomicRMW/Binary Operators:
    BIN_OPERATION,

    // cmpxchg:
    SUCCESS_ATOMIC_ORDERING,
    FAILURE_ATOMIC_ORDERING,

    // Arguments:
    ARGUMENT_IDX,

    // Cast:
    NEW_TYPE,

    // icmp/fcmp:
    PREDICATE,

    // GEP:
    SOURCE_TYPE,
    RESULT_TYPE,
    FIELDS,

    // Function Attributes
    ALLOC_KIND,
    PATH_TYPE,

    // Arg Attributes
    NON_NULL,
    READ_ONLY,
    WRITE_ONLY,
    STRUCT_RET,

    // Debug Metadata:
    DBG_FILE,
    DBG_LINE,
    DBG_COLUMN,
    TITLE,
    LOC,

    // Landing pad flags:
    LANDING_FLAG,
};

enum EdgeProperty {
    PHI_BLOCK,
    ARGUMENT_INDEX,

    // CFG:
    CFG_TYPE,
};

enum CFGEdgeProperty {
    CFG_DEFAULT,
    CFG_TRUE_PATH,
    CFG_FALSE_PATH,
    CFG_CALL,
    CFG_UNWIND,
    CFG_TERMINATOR,
    CFG_SWITCH,
};

constexpr std::string_view edge_type_string(EdgeType type) {
    switch(type) {
        case EdgeType::LHS: return "LHS";
        case EdgeType::RHS: return "RHS";
        case EdgeType::LOAD_FROM: return "LOAD_FROM";
        case EdgeType::POINTER: return "POINTER";
        case EdgeType::COMPARE: return "COMPARE";
        case EdgeType::NEW: return "NEW";
        case EdgeType::CALLS: return "CALLS";
        case EdgeType::ARGUMENT: return "ARG";
        case EdgeType::RETURNS: return "RETURNS";
        case EdgeType::RETURN_VALUE: return "RETURN_VALUE";
        case EdgeType::PARAMETER_OF: return "PARAMETER";
        case EdgeType::ARGUMENT_TO: return "ARGUMENT_TO";
        case EdgeType::SOURCE: return "SRC";
        case EdgeType::CONDITION: return "CONDITION";
        case EdgeType::PHI_CANDIDATE: return "CANDIDATE";
        case EdgeType::AGGREGATE: return "AGGREGATE";
        case EdgeType::VALUE: return "VALUE";
        case EdgeType::TRUE_PATH: return "TRUE_PATH";
        case EdgeType::FALSE_PATH: return "FALSE_PATH";
        case EdgeType::CASE: return "CASE";
        case EdgeType::CASE_CONDITION: return "CASE_CONDITION";
        case EdgeType::CASE_SUCCESSOR: return "CASE_SUCCESSOR";
        case EdgeType::CASE_DEFAULT_SUCCESSOR: return "CASE_DEFAULT_SUCCESSOR";
        case EdgeType::ALIAS_OF: return "ALIAS_OF";
        case EdgeType::CFG: return "CFG";
        case EdgeType::IN_BLOCK: return "IN_BLOCK";
        case EdgeType::IN_FUNCTION: return "IN_FUNCTION";
        default: return "Unknown";
    }
};

constexpr std::string_view node_property_string(NodeProperty prop) {
    switch(prop) {
        case NodeProperty::TYPE: return "type";
        case NodeProperty::RETURN_TYPE: return "return_type";
        case NodeProperty::ALLOCATED_TYPE: return "allocated_type";
        case NodeProperty::RESULT_TYPE: return "result_type";
        case NodeProperty::SOURCE_TYPE: return "source_type";
        case NodeProperty::ATOMIC_ORDERING: return "atomic_order";
        case NodeProperty::BIN_OPERATION: return "operation";
        case NodeProperty::SUCCESS_ATOMIC_ORDERING: return "atomic_order_success";
        case NodeProperty::FAILURE_ATOMIC_ORDERING: return "atomic_order_failure";
        case NodeProperty::ARGUMENT_IDX: return "argument_index";
        case NodeProperty::NEW_TYPE: return "new_type";
        case NodeProperty::PREDICATE: return "predicate";
        case NodeProperty::FIELDS: return "indices";
        case NodeProperty::ALLOC_KIND: return "alloc_kind";
        case NodeProperty::PATH_TYPE: return "path_type";
        case NodeProperty::NON_NULL: return "non_null";
        case NodeProperty::READ_ONLY: return "read_only";
        case NodeProperty::WRITE_ONLY: return "write_only";
        case NodeProperty::STRUCT_RET: return "sret";
        case NodeProperty::DBG_FILE: return "file";
        case NodeProperty::DBG_LINE: return "line";
        case NodeProperty::DBG_COLUMN: return "column";
        case NodeProperty::LANDING_FLAG: return "landing_flag";
        case NodeProperty::TITLE: return "title";
        case NodeProperty::LOC: return "location";
        default: return "Unknown";
    }
};

constexpr std::string_view edge_property_string(EdgeProperty prop) {
    switch(prop) {
        case EdgeProperty::PHI_BLOCK: return "phi_block";
        case EdgeProperty::ARGUMENT_INDEX: return "argument_index";
        case EdgeProperty::CFG_TYPE: return "cfg_type";
        default: return "Unknown";
    }
};

constexpr std::string_view cfg_property_string(CFGEdgeProperty type) {
    switch(type) {
        case CFGEdgeProperty::CFG_DEFAULT: return "default";
        case CFGEdgeProperty::CFG_TRUE_PATH: return "true_path";
        case CFGEdgeProperty::CFG_FALSE_PATH: return "false_path";
        case CFGEdgeProperty::CFG_UNWIND: return "unwind";
        case CFGEdgeProperty::CFG_CALL: return "call";
        case CFGEdgeProperty::CFG_TERMINATOR: return "terminator";
        case CFGEdgeProperty::CFG_SWITCH: return "switch";
        default: return "Unknown";
    }
};

template<typename T>
std::string getLLVMString(const T type) {
    static_assert(
        std::is_base_of_v<llvm::Type, std::remove_pointer_t<T>> ||
        std::is_base_of_v<llvm::Value, std::remove_pointer_t<T>> ||
        std::is_base_of_v<llvm::Metadata, std::remove_pointer_t<T>>,
        "T must be derived from llvm::Type, Value, or Metadata."
    );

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

/*
 * Nodes defined here will always be created when using NodeManager::getOrCreateNode.
*/
inline bool alwaysCreateNodeType(NodeType nodeType) {
    static constexpr NodeType AlwaysGenerate[2] = { 
        NodeType::CONSTANT_INT,
        NodeType::NULL_VALUE
    };

    static_assert(std::ranges::is_sorted(AlwaysGenerate),
        "AlwaysGenerate array must be sorted per NodeType enum.");

    return std::binary_search(std::begin(AlwaysGenerate), std::end(AlwaysGenerate), nodeType);
}

inline bool isIntegerProperty(NodeProperty p) {
    return p == NodeProperty::DBG_LINE ||
        p == NodeProperty::DBG_COLUMN ||
        p == NodeProperty::ARGUMENT_IDX;
}

inline bool isIntegerProperty(EdgeProperty p) {
    return p == EdgeProperty::ARGUMENT_INDEX;
}

inline bool isBooleanProperty(NodeProperty p) {
    return p == NodeProperty::NON_NULL ||
        p == NodeProperty::READ_ONLY ||
        p == NodeProperty::WRITE_ONLY ||
        p == NodeProperty::STRUCT_RET;
}
