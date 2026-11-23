#pragma once

#include "graph/base/GraphInfo.h"
#include "graph/base/GraphNode.h"
#include "parsing/OperationParserPass.h"
// #include "parsing/PrimitiveParsingInfo.h"

#include <llvm/IR/Instructions.h>
// using namespace PrimitiveInfo;

class ThreadCreateNode : public GraphNode {
public:
    ThreadCreateNode(const llvm::CallBase *inst, NodeManager *nodeMgr) :
        GraphNode(inst, nodeMgr, NodeType::THREAD_CREATE, inst->getName().str(), {"ThreadCreate"}) {

        // addOperationEdge(inst, nodeMgr, OArgumentType::THREAD_HANDLE, EdgeType::THREAD_HANDLE);
        // addOperationEdge(inst, nodeMgr, OArgumentType::THREAD_ROUTINE, EdgeType::THREAD_ROUTINE);
        // addOperationEdge(inst, nodeMgr, OArgumentType::THREAD_DATA, EdgeType::THREAD_DATA);
    }

    void handleOperation(const Operation op) {
        llvm::errs() << std::to_string(op.kind) << "\n";
        llvm::errs() << std::to_string(op.kind) << "\n";
        llvm::errs() << std::to_string(op.kind) << "\n";
        llvm::errs() << std::to_string(op.kind) << "\n";
        llvm::errs() << std::to_string(op.kind) << "\n";
    }

private:
    // void addOperationEdge(const llvm::CallBase *inst, NodeManager *nodeMgr,
        // OArgumentType oType, EdgeType edgeType) {
        
        // auto node = getOperationArgNode(inst, oType, nodeMgr);
        // if (node)
            // addEdge(*node, edgeType);
    // }
};
