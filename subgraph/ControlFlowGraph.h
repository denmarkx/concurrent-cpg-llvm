#pragma once

#include "graph/base/NodeManager.h"
#include "subgraph/Subgraph.h"

class ControlFlowGraph : public Subgraph {
public:
    ControlFlowGraph(NodeManager &nodeMgr) : Subgraph(nodeMgr) {}
    bool runOnModule(llvm::Module&) override;

};