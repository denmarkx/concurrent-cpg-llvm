#include "graph/nodes/BasicBlockNode.h"
#include "graph/base/NodeTypes.h"

BasicBlockNode::BasicBlockNode(const llvm::BasicBlock *bb, const NodeManager* nodeMgr) 
    : GraphNode(bb, nodeMgr, NodeType::BASIC_BLOCK, bb->getName().str(), {"BasicBlock"}) {}