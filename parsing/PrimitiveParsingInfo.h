#pragma once

#include "llvm/IR/Attributes.h"
#include "llvm/IR/Function.h"

#include <string>
#include <string_view>
#include <unordered_map>

namespace PrimitiveInfo {
    enum OperationType {
        THREAD_CREATE,
    };

    enum OArgumentType {
        THREAD_HANDLE,
        THREAD_ATTRIBUTES,
        THREAD_ROUTINE,
        THREAD_DATA,        
    };

    struct Operation {
        PrimitiveInfo::OperationType type;
        std::vector<PrimitiveInfo::OArgumentType> arguments;
    };

    inline void addOperationAttribute(llvm::Function *func, Operation operation) {
        func->addFnAttr("operation_type", std::to_string(operation.type));
        for (size_t i=0; i < operation.arguments.size(); i++) {
            llvm::Attribute attr = llvm::Attribute::get(func->getContext(), 
                "operation_arg_type", std::to_string(operation.arguments[i]));
            func->addParamAttr(i, attr);
        }
    }
};

