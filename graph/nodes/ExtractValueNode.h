#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class ExtractValueNode : public GraphNode {
public:
    ExtractValueNode(const llvm::ExtractValueInst *inst, NodeManager *nodeMgr) :
        GraphNode(inst, nodeMgr, NodeType::EXTRACT_VALUE, inst->getName().str(), {"ExtractValue"}) {

            const GraphNode &aggregate = nodeMgr->getOrCreateNode(inst->getAggregateOperand());
            addEdge(aggregate, EdgeType::AGGREGATE);

        }
};
