#pragma once

#include "subgraph/Subgraph.h"

class ControlFlowGraph : public Subgraph {
    bool runOnModule(llvm::Module&) override;

};