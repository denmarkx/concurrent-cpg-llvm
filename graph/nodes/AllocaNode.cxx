#include "graph/nodes/AllocaNode.h"
#include "graph/base/GraphInfo.h"

AllocaNode::AllocaNode(const llvm::AllocaInst *inst, NodeManager* nodeMgr) 
    : GraphNode(inst, nodeMgr, NodeType::ALLOCA, inst->getName().str(), {"Alloca"}) {
         addProperty(NodeProperty::ALLOCATED_TYPE, getLLVMString(inst->getAllocatedType()));
         addProperty(NodeProperty::TYPE, getLLVMString(inst->getType()));
    }
