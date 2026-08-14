#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

/*
* https://llvm.org/docs/LangRef.html#icmp-instruction
*   <result> = icmp <cond> <ty> <op1>, <op2>
* 
* https://llvm.org/docs/LangRef.html#fcmp-instruction
*   <result> = fcmp <cond> <ty> <op1>, <op2>
*/

class CompareNode : public GraphNode {
public:
    CompareNode(const llvm::CmpInst *inst, NodeManager *nodeMgr) :
        GraphNode(inst, nodeMgr, NodeType::CMP, inst->getName().str(), {"Compare"}) {

        addProperty(NodeProperty::PREDICATE, inst->getPredicateName(inst->getPredicate()));
        addEdge(inst->getOperand(0), EdgeType::LHS);
        addEdge(inst->getOperand(1), EdgeType::RHS);
    }
};
