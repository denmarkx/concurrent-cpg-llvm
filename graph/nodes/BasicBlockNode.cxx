#include "graph/nodes/BasicBlockNode.h"
#include "graph/base/GraphInfo.h"

BasicBlockNode::BasicBlockNode(const llvm::BasicBlock *bb, NodeManager* nodeMgr) 
    : GraphNode(bb, nodeMgr, NodeType::BASIC_BLOCK, bb->getName().str(), {"BasicBlock"}) {}