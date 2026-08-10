#include "graph/nodes/StoreNode.h"
#include "graph/base/GraphInfo.h"

StoreNode::StoreNode(const llvm::StoreInst *inst, NodeManager* nodeMgr) 
    : GraphNode(inst, nodeMgr, NodeType::STORE, "store", {"Store"}) {
        addEdge(inst->getValueOperand(), EdgeType::LHS);
        addEdge(inst->getPointerOperand(), EdgeType::RHS);

        addProperty(ATOMIC_ORDERING, getLLVMString(inst->getOrdering()));
    }
