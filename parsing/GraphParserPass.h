#pragma once

class NodeManager;

#include "llvm/IR/Instruction.h"

#include "llvm/Analysis/Passes.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/Value.h"
#include "llvm/Pass.h"

class GraphParserPass : public llvm::ModulePass {
public:
    GraphParserPass(NodeManager &nodeMgr) : llvm::ModulePass(ID), _nodeMgr(nodeMgr) {}
    bool runOnModule(llvm::Module&) override;

public:
    static char ID;

private:
    NodeManager &_nodeMgr;
};
