#pragma once

#include "graph/base/NodeManager.h"
#include "llvm/IR/Instruction.h"

#include "llvm/Analysis/Passes.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/Value.h"
#include "llvm/Pass.h"

/*
 * Subgraph is a base class for graphs that don't fall under the base graph.
 * The derived class is responsible for registering the pass.
*/
class Subgraph : public llvm::ModulePass {
public:
    Subgraph(NodeManager &nodeMgr) : llvm::ModulePass(ID), _nodeMgr(nodeMgr) {}
    virtual bool runOnModule(llvm::Module&) = 0;
    virtual ~Subgraph() = default;

public:
    static char ID;

protected:
    NodeManager &_nodeMgr;
};

inline char Subgraph::ID = 0;
