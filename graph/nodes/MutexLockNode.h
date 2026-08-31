#pragma once

#include "graph/base/GraphInfo.h"
#include "graph/base/GraphNode.h"
#include "parsing/PrimitiveParsingInfo.h"

#include <llvm/IR/Instructions.h>
using namespace PrimitiveInfo;

class MutexLockNode : public GraphNode {
public:
    MutexLockNode(const llvm::CallBase *inst, NodeManager *nodeMgr) :
        GraphNode(inst, nodeMgr, NodeType::MUTEX_LOCK, inst->getName().str(), {"MutexLock"}) {

        addOperationEdge(inst, nodeMgr, OArgumentType::MUTEX_HANDLE, EdgeType::E_MUTEX_LOCK);
    }

private:
    void addOperationEdge(const llvm::CallBase *inst, NodeManager *nodeMgr,
        OArgumentType oType, EdgeType edgeType) {
        
        auto node = getOperationArgNode(inst, oType, nodeMgr);
        if (node)
            addEdge(*node, edgeType);
    }
};
