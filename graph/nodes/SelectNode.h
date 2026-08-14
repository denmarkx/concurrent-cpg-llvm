#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class SelectNode : public GraphNode {
public:
    SelectNode(const llvm::SelectInst *inst, NodeManager *nodeMgr) :
        GraphNode(inst, nodeMgr, NodeType::SELECT, inst->getName().str(), {"Select"}) {

        GraphNode &predicate = nodeMgr->getOrCreateNode(inst->getCondition());
        addEdge(predicate, EdgeType::CONDITION);

        GraphNode &trueNode = nodeMgr->getOrCreateNode(inst->getTrueValue());
        addEdge(trueNode, EdgeType::TRUE_PATH);

        GraphNode &falseNode = nodeMgr->getOrCreateNode(inst->getFalseValue());
        addEdge(falseNode, EdgeType::FALSE_PATH);
    }
};
