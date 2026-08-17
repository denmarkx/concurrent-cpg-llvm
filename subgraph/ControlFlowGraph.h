#pragma once

#include "graph/base/GraphEdge.h"
#include "graph/base/GraphInfo.h"
#include "graph/base/GraphNode.h"
#include "graph/nodes/FunctionNode.h"
#include "graph/base/NodeManager.h"
#include "subgraph/Subgraph.h"
#include "subgraph/SubgraphManager.h"

#include <vector>

class ControlFlowGraph : public Subgraph {
public:
    ControlFlowGraph(NodeManager &nodeMgr, SubgraphManager &subgraphMgr) 
        : Subgraph(nodeMgr, subgraphMgr, SubgraphType::CONTROL_FLOW) {}

    bool runOnModule(llvm::Module&) override;
    void getAnalysisUsage(llvm::AnalysisUsage&) const override;

private:
    void addEdge(const GraphNode&, const GraphNode&, CFGEdgeProperty property=CFG_DEFAULT);

    void visitFunction(const FunctionNode&);
    void visitBlock(const BasicBlockNode&);
    void visitInstruction(const GraphNode*, const GraphNode&);
};
