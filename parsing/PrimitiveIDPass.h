 #pragma once

#include "parsing/PrimitiveParsingInfo.h"

#include "llvm/ADT/StringRef.h"
#include "llvm/Analysis/Passes.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/Value.h"
#include "llvm/Pass.h"
#include <unordered_map>

class PrimitiveIDPass : public llvm::ModulePass {
public:
    static char ID;

    PrimitiveIDPass(llvm::Module &ltoModule) : llvm::ModulePass(ID), _lto(ltoModule) {}
    bool runOnModule(llvm::Module&) override;

private:
    bool isDeclaration(llvm::Module&, llvm::StringRef) const;
    llvm::Function* findNonLTOCaller(llvm::Module&, const llvm::Function*) const;

private:
    llvm::Module &_lto;

    const std::unordered_map<std::string_view, PrimitiveInfo::OperationAttribute> OperationLookupTable = {
        {"pthread_create", PrimitiveInfo::OperationAttribute::THREAD_CREATE},
    };
};
