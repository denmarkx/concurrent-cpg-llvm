#pragma once

#include "graph/base/GraphEdge.h"
#include "graph/base/GraphInfo.h"
#include "graph/base/GraphNode.h"
#include "graph/nodes/FunctionNode.h"
#include "graph/base/NodeManager.h"
#include "subgraph/Subgraph.h"

#include <vector>

class ControlFlowGraph : public Subgraph {
public:
    ControlFlowGraph(NodeManager &nodeMgr) : Subgraph(nodeMgr) {}
    bool runOnModule(llvm::Module&) override;

private:
    void addEdge(const GraphNode&, const GraphNode&, CFGEdgeProperty property=CFG_DEFAULT);

    void visitFunction(const FunctionNode&);
    void visitBlock(const BasicBlockNode&);

private:
    std::vector<GraphEdge> _edges;
};
