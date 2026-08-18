#pragma once

#include "llvm/IR/Function.h"

#include <string_view>
#include <unordered_map>

namespace PrimitiveInfo {
    enum OperationAttribute {
        THREAD_CREATE,
    };

    inline std::string_view getOperationName(OperationAttribute attribute) {
        static const std::unordered_map<OperationAttribute, std::string_view> OpAttrLookup = {
            { OperationAttribute::THREAD_CREATE, "thread_new" },
        };
        return OpAttrLookup.at(attribute);
    }

    inline void addOperationAttribute(llvm::Function *func, OperationAttribute attribute) {
        func->addFnAttr(getOperationName(attribute));
    }

};