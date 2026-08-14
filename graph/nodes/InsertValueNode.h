#pragma once

#include "graph/base/GraphNode.h"
#include "llvm/IR/Value.h"

#include <llvm/IR/Instructions.h>

/*
 * https://llvm.org/docs/LangRef.html#insertvalue-instruction
 * <result> = insertvalue <aggregate type> <val>, <ty> <elt>, <idx>{, <idx>}*
 *    <val> may be poison and indicative of a new aggregate.
*/

class InsertValueNode : public GraphNode {
public:
    InsertValueNode(const llvm::InsertValueInst *inst, NodeManager *nodeMgr) :
        GraphNode(inst, nodeMgr, NodeType::INSERT_VALUE, inst->getName().str(), {"InsertValue"}) {

            if (inst->getAggregateOperand()->getValueID() != llvm::Value::PoisonValueVal) {
                const GraphNode &aggregate = nodeMgr->getOrCreateNode(inst->getAggregateOperand());
                addEdge(aggregate, EdgeType::AGGREGATE);
            }

            const GraphNode &value = nodeMgr->getOrCreateNode(inst->getInsertedValueOperand());
            addEdge(value, EdgeType::VALUE);
    }
};
