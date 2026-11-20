#pragma once

#include "llvm/IR/Module.h"
#include "llvm/IR/Value.h"
#include "llvm/Pass.h"

class NodeManager;

class OperationParserPass : public llvm::ModulePass {
public:
    explicit OperationParserPass(NodeManager &nodeMgr) : llvm::ModulePass(ID), _nodeMgr(nodeMgr) {}
    bool runOnModule(llvm::Module&) override;

public:
    static char ID;

private:
    NodeManager &_nodeMgr;
};
