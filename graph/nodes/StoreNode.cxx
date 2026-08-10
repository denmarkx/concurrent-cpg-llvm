#include "graph/nodes/StoreNode.h"
#include "graph/base/GraphInfo.h"

StoreNode::StoreNode(const llvm::StoreInst *inst, NodeManager* nodeMgr) 
    : GraphNode(inst, nodeMgr, NodeType::STORE, "store", {"Store"}) {
        GraphNode &lhs = nodeMgr->getOrCreateNode(inst->getValueOperand());
        GraphNode &rhs = nodeMgr->getOrCreateNode(inst->getPointerOperand());
        addEdge(lhs, EdgeType::LHS);
        addEdge(rhs, EdgeType::RHS);

        addProperty(ATOMIC_ORDERING, getLLVMString(inst->getOrdering()));
    }
