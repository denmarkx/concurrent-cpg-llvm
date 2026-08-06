#include "graph/nodes/FunctionNode.h"
#include "graph/base/NodeTypes.h"

FunctionNode::FunctionNode(const llvm::Function *f) 
    : GraphNode(f, NodeType::FUNCTION, "name", {"Function"}) {}