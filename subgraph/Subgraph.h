#pragma once

#include "graph/base/GraphEdge.h"
#include "graph/base/NodeManager.h"
#include "subgraph/SubgraphManager.h"
#include "llvm/IR/Instruction.h"

#include "llvm/Analysis/Passes.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/Value.h"
#include "llvm/Pass.h"
#include <vector>

/*
 * Subgraph is a base class for graphs that don't fall under the base graph.
 * The derived class is responsible for registering the pass.
*/
class Subgraph : public llvm::ModulePass {
public:
    Subgraph(NodeManager &nodeMgr, SubgraphManager &subgraphMgr, SubgraphType type) 
        : llvm::ModulePass(ID), _nodeMgr(nodeMgr), _subgraphMgr(subgraphMgr), _type(type) {}

    virtual bool runOnModule(llvm::Module&) = 0;
    virtual ~Subgraph() = default;

protected:
    void insertNode(const GraphNode* node) {
        // _nodes.push_back(node);
    }

    void insertEdge(const GraphEdge *edge) {
        _subgraphMgr.addEdge(_type, edge);
    }

public:
    static char ID;

protected:
    NodeManager &_nodeMgr;
    SubgraphManager &_subgraphMgr;
    SubgraphType _type;
};

inline char Subgraph::ID = 0;
