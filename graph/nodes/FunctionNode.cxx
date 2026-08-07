#include "graph/nodes/FunctionNode.h"
#include "graph/base/NodeTypes.h"

FunctionNode::FunctionNode(const llvm::Function *f, const NodeManager* nodeMgr) 
    : GraphNode(f, nodeMgr, NodeType::FUNCTION, f->getName().str(), {"Function"}) {}