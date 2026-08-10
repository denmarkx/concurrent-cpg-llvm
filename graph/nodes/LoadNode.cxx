#include "graph/nodes/LoadNode.h"
#include "graph/base/GraphInfo.h"

LoadNode::LoadNode(const llvm::LoadInst *inst, NodeManager* nodeMgr) 
    : GraphNode(inst, nodeMgr, NodeType::LOAD, "todo", {"Load"}) {
        addEdge(inst->getPointerOperand(), EdgeType::LOAD_FROM);
        addProperty(ATOMIC_ORDERING, getLLVMString(inst->getOrdering()));
    }
