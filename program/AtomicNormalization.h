#pragma once

#include "program/OperationSummary.h"
#include "llvm/IR/Module.h"

unsigned int inlineAtomicHelpers(llvm::Module &m, const OperationIndex &s);