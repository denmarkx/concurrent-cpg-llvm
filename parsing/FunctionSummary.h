#pragma once

#include "llvm/IR/Instructions.h"

struct FunctionSummary {
    const llvm::Function *function;
    const llvm::Function *dispatchOf;
};
