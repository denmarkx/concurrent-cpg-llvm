 #pragma once

#include "parsing/PrimitiveParsingInfo.h"

#include "llvm/ADT/StringRef.h"
#include "llvm/Analysis/Passes.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/Value.h"
#include "llvm/Pass.h"
#include <string_view>
#include <unordered_map>

using namespace PrimitiveInfo;

/*
 * CallerInfo mixes between the regular and LTO module.
 * nonLTOFunction is the declaration present in regular module.
 * operationCall is from LTO module, IE: pthread_create.
 *
 * ltoFunction is the LTO module's version of nonLTOFunction.
*/
struct CallerInfo {
    const llvm::Function *nonLTOFunction;
    const llvm::Function *ltoFunction;
    const llvm::CallBase *operationCall;
};

class PrimitiveIDPass : public llvm::ModulePass {
public:
    static char ID;

    PrimitiveIDPass(llvm::Module *ltoModule) : llvm::ModulePass(ID), _lto(ltoModule) {}
    bool runOnModule(llvm::Module&) override;

private:
    std::optional<CallerInfo> findNonLTOCaller(llvm::Module&, const llvm::Function*) const;
    void identifyArguments(llvm::Module&, const CallerInfo, const Operation);
    const llvm::SmallVector<const llvm::Function*, 4> findCommonFunction(llvm::Module&, const llvm::Function*) const;
    bool isEHNBlock(const llvm::BasicBlock*) const;

private:
    llvm::Module *_lto;

    const std::unordered_map<std::string_view, Operation> OperationLookupTable = {
        {"pthread_create", Operation(
            NodeType::THREAD_CREATE,
            {
                OArgumentType::THREAD_HANDLE,
                OArgumentType::THREAD_ATTRIBUTES,
                OArgumentType::THREAD_ROUTINE,
                OArgumentType::THREAD_DATA
            }
        )},
        {"pthread_mutex_lock", Operation(
            NodeType::MUTEX_LOCK,
            {
                OArgumentType::MUTEX_HANDLE
            }
        )},
    };
};
