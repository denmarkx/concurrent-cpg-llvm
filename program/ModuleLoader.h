#pragma once

#include "llvm/ADT/StringRef.h"
#include "llvm/IR/Module.h"
#include <memory>

std::unique_ptr<llvm::Module> loadModules(llvm::StringRef paths, llvm::LLVMContext &ctx);
