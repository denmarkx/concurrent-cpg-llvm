#pragma once

#include "graph/base/GraphInfo.h"
#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class GetElementPtrNode : public GraphNode {
public:
    GetElementPtrNode(const llvm::GetElementPtrInst *inst, NodeManager *nodeMgr) :
        GraphNode(inst, nodeMgr, NodeType::GEP, inst->getName().str(), {"GetElementPtr"}) {

        addProperty(NodeProperty::RESULT_TYPE, getLLVMString(inst->getResultElementType()));
        addProperty(NodeProperty::SOURCE_TYPE, getLLVMString(inst->getSourceElementType()));
        
        GraphNode &pointer = nodeMgr->getOrCreateNode(inst->getPointerOperand());
        addEdge(pointer, EdgeType::SOURCE);
    }
};
