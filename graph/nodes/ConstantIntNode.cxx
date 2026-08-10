#include "graph/nodes/ConstantIntNode.h"
#include "graph/base/GraphInfo.h"

ConstantIntNode::ConstantIntNode(const llvm::ConstantInt *v, NodeManager* nodeMgr) 
    : GraphNode(v, nodeMgr, NodeType::CONSTANT_INT, v->getName().str(), {"ConstantInt"}) {
}
