#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class AllocaNode : public GraphNode {
public:
    AllocaNode(const llvm::AllocaInst*, const NodeManager*);
};
