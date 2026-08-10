#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class LoadNode : public GraphNode {
public:
    LoadNode(const llvm::LoadInst*, NodeManager*);
};
