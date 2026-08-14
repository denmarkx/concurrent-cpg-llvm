#pragma once

#include "graph/base/GraphNode.h"
#include "llvm/IR/GlobalAlias.h"

class GlobalAliasNode : public GraphNode {
public:
    GlobalAliasNode(const llvm::GlobalAlias *inst, NodeManager *nodeMgr) :
        GraphNode(inst, nodeMgr, NodeType::GLOBAL_ALIAS, inst->getName().str(), {"GlobalAlias"}) {

        addEdge(nodeMgr->getOrCreateNode(inst->getAliasee()), EdgeType::ALIAS_OF);
    }
};
