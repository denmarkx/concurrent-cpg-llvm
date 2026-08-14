#pragma once

#include "graph/base/GraphNode.h"
#include "llvm/IR/BasicBlock.h"

#include <llvm/IR/Instructions.h>
#include <llvm/IR/Constants.h>

class SwitchCase : public GraphNode {
    typedef llvm::SwitchInst::CaseHandleImpl<const llvm::SwitchInst, 
        const llvm::ConstantInt, const llvm::BasicBlock> CaseType;

public:
    SwitchCase(const llvm::SwitchInst *inst, NodeManager *nodeMgr, CaseType switchCase):
        GraphNode(inst, nodeMgr, NodeType::SWITCH_CASE, inst->getName().str(), {"Case"}) {

        // getCaseValue reinterpret casts the case to a ConstantIntT from a llvm::Value.
        GraphNode &conditionNode = nodeMgr->getOrCreateNode(
            reinterpret_cast<const llvm::Value*>(switchCase.getCaseValue()));

        GraphNode &caseBlock = nodeMgr->getOrCreateNode(switchCase.getCaseSuccessor());
        
        addEdge(conditionNode, EdgeType::CASE_CONDITION);
        addEdge(caseBlock, EdgeType::CASE_SUCCESSOR);
    }
};

class SwitchNode : public GraphNode {
public:
    SwitchNode(const llvm::SwitchInst *inst, NodeManager *nodeMgr): 
        GraphNode(inst, nodeMgr, NodeType::SWITCH, inst->getName().str(), {"Switch"}) {

        for (const auto &switchCase : inst->cases()) {
            SwitchCase *caseNode = new SwitchCase(inst, nodeMgr, switchCase);
            _children.push_back(caseNode);

            addEdge(*caseNode, EdgeType::CASE);
        }

        GraphNode &defaultBlock = nodeMgr->getOrCreateNode(inst->getDefaultDest());
        addEdge(defaultBlock, EdgeType::CASE_DEFAULT_SUCCESSOR);
    }
};
