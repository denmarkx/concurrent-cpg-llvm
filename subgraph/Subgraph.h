#pragma once

#include "graph/base/GraphEdge.h"
#include "graph/base/NodeManager.h"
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
    Subgraph(NodeManager &nodeMgr) : llvm::ModulePass(ID), _nodeMgr(nodeMgr) {}
    virtual bool runOnModule(llvm::Module&) = 0;
    virtual ~Subgraph() = default;

    std::vector<const GraphNode*>& getNodes() { return _nodes; }
    std::vector<const GraphEdge*>& getEdges() { return _edges; }

protected:
    void insertNode(const GraphNode* node) {
        _nodes.push_back(node);
    }

    void insertEdge(const GraphEdge* edge) {
        _edges.push_back(edge);
    }

public:
    static char ID;

protected:
    NodeManager &_nodeMgr;

    /*
     * The subgraph may populate the base graph with
     * new nodes and edges. Those are kept here and
     * eventually propagated down to the builder.
    */
    std::vector<const GraphNode*> _nodes;
    std::vector<const GraphEdge*> _edges;
};

inline char Subgraph::ID = 0;
