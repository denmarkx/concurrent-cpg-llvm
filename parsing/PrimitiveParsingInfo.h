#pragma once

#include "graph/base/GraphInfo.h"
#include "graph/base/GraphNode.h"
#include "graph/base/NodeManager.h"
#include "llvm/IR/Attributes.h"
#include "llvm/IR/Function.h"

#include <optional>
#include <string>
#include <string_view>

namespace PrimitiveInfo {
    static std::string_view OFunctionAttrName = "operation_type";
    static std::string_view OArgumentAttrName = "operation_arg_type";

    enum OArgumentType {
        THREAD_HANDLE,
        THREAD_ATTRIBUTES,
        THREAD_ROUTINE,
        THREAD_DATA,
        MUTEX_HANDLE,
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
                llvm::Attribute attr = f->getFnAttribute(OFunctionAttrName);
                std::string value = attr.getValueAsString().str();
                return (NodeType) std::stoi(value);
            }
        }
        return NodeType::UNKNOWN_NODE;
    }

    /*
     * Given a call inst and an OArgType, return the argument.
    */
    inline llvm::Value* getOperationArg(const llvm::CallBase *inst, OArgumentType argType) {
        if (!inst) return nullptr;

        const llvm::Function *function = inst->getCalledFunction();
        if (!function) return nullptr;

        llvm::AttributeList attributes = function->getAttributes();
        for (size_t i=0; i < inst->arg_size(); i++) {
            llvm::Attribute attr = attributes.getParamAttr(i, OArgumentAttrName);
            if (!attr.isValid()) continue;

            OArgumentType type = (OArgumentType) std::stoi(attr.getValueAsString().str());
            if (type == argType)
                return inst->getArgOperand(i);
        }

        return nullptr;
    }

    /*
     * Same as getOperationArg, but returns the graph node if it exists.
    */
    inline std::optional<GraphNode> getOperationArgNode(const llvm::CallBase *inst, 
            OArgumentType argType, NodeManager *nodeMgr) {
        llvm::Value *v = getOperationArg(inst, argType);
        if (!v) return {};
        return nodeMgr->getOrCreateNode(v);
    }

};
