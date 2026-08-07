#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class BasicBlockNode : public GraphNode {
public:
    BasicBlockNode(const llvm::BasicBlock*, const NodeManager*);
};
