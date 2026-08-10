#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

class StoreNode : public GraphNode {
public:
    StoreNode(const llvm::StoreInst*, NodeManager*);
};
