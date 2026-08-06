#pragma once

#include "llvm/Analysis/Passes.h"
#include "llvm/IR/Module.h"
#include "llvm/Pass.h"

class GraphParserPass : public llvm::ModulePass {
public:
    GraphParserPass() : llvm::ModulePass(ID) {}
    bool runOnModule(llvm::Module&) override;

public:
    static char ID;
};
