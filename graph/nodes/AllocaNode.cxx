#include "graph/nodes/AllocaNode.h"
#include "graph/base/NodeTypes.h"

AllocaNode::AllocaNode(const llvm::AllocaInst *inst, const NodeManager* nodeMgr) 
    : GraphNode(inst, nodeMgr, NodeType::ALLOCA, inst->getName().str(), {"Alloca"}) {}