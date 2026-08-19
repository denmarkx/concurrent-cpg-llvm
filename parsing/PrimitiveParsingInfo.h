#pragma once

#include "graph/base/GraphInfo.h"
#include "llvm/IR/Attributes.h"
#include "llvm/IR/Function.h"

#include <string>
#include <string_view>
#include <unordered_map>

namespace PrimitiveInfo {
    static std::string_view OFunctionAttrName = "operation_type";
    static std::string_view OArgumentAttrName = "operation_arg_type";

    enum OArgumentType {
        THREAD_HANDLE,
        THREAD_ATTRIBUTES,
        THREAD_ROUTINE,
        THREAD_DATA,
    };

    struct Operation {
        NodeType type;
        std::vector<PrimitiveInfo::OArgumentType> arguments;
    };

    /*
     * Inserts operation type and arg_type function attributes for the given operation.
    */
    inline void addOperationAttribute(llvm::Function *func, Operation operation) {
        func->addFnAttr(OFunctionAttrName, std::to_string(operation.type));
        for (size_t i=0; i < operation.arguments.size(); i++) {
            llvm::Attribute attr = llvm::Attribute::get(func->getContext(), 
                OArgumentAttrName, std::to_string(operation.arguments[i]));
            func->addParamAttr(i, attr);
        }
    }

    /*
     * Returns the associated NodeType if the given call is identified as some concurrency operation.
    */
    inline const NodeType getConcurrencyNode(const llvm::CallBase *inst) {
        if (const llvm::Function *f = inst->getCalledFunction()) {
            if (f->hasFnAttribute(OFunctionAttrName)) {
                llvm::Attribute attr = f->getFnAttribute(OArgumentAttrName);
                std::string value = attr.getValueAsString().str();
                return (NodeType) std::stoi(value);
            }
        }
        return NodeType::UNKNOWN_NODE;
    }

};
