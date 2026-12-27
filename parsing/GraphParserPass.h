#pragma once

class NodeManager;

#include "llvm/IR/Instruction.h"

#include "llvm/Analysis/Passes.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/Value.h"
#include "llvm/Pass.h"

class GraphParserPass : public llvm::ModulePass {
public:
    using KeepF = std::function<bool(const llvm::Function&)>;

    GraphParserPass(NodeManager &nodeMgr, KeepF keep = nullptr, bool allGlobals = true)
        : llvm::ModulePass(ID), _nodeMgr(nodeMgr), _keep(std::move(keep)), _allGlobals(allGlobals) {}
    bool runOnModule(llvm::Module&) override;

public:
    static char ID;

private:
    void finishNames(NodeManager &nodeMgr);

private:
    NodeManager &_nodeMgr;
    KeepF _keep;
    bool _allGlobals;
};
