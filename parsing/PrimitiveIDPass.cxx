#include "PrimitiveIDPass.h"
#include "parsing/PrimitiveParsingInfo.h"

#include "llvm/ADT/StringRef.h"
#include "llvm/IR/Attributes.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/InstrTypes.h"
#include "llvm/IR/User.h"
#include "llvm/Support/FileSystem.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/IR/CFG.h"

#include <system_error>
#include <unordered_map>

bool PrimitiveIDPass::runOnModule(llvm::Module &module) {
    // Look for any direct instances of the operations in the regular module.
    for (const auto &[k, op] : OperationLookupTable) {
        llvm::Function *opFunc = module.getFunction(k);
        if (!opFunc) continue;

        PrimitiveInfo::addOperationAttribute(opFunc, op);
    }

    // Look for any instances of the operations in the LTO module.
    for (const auto &[k, operation] : OperationLookupTable) {
        const llvm::Function *ltoFunction = _lto->getFunction(k);
        if (!ltoFunction) continue;

        auto callInfo = findNonLTOCaller(module, ltoFunction);
        if (!callInfo) continue;
        
        identifyArguments(module, *callInfo, operation);
        PrimitiveInfo::addOperationAttribute(callInfo->nonLTOFunction, operation);
        // PrimitiveInfo::addOperationAttribute(f, attr);
        // if (f) {
            // llvm::errs() << "found in: " << f->getName() << "\n";
            // PrimitiveInfo::addOperationAttribute(f, attr);
        // }
    //     PrimitiveInfo::addOperationAttribute(f, attr);
    }

    std::error_code error;
    llvm::raw_fd_ostream fs("out.ll", error, llvm::sys::fs::OpenFlags::OF_None);
    module.print(fs, nullptr);
    return true;
}

std::optional<CallerInfo> PrimitiveIDPass::findNonLTOCaller(llvm::Module &module, 
    const llvm::Function *function) const {
    
    for (const llvm::User *user : function->users()) {
        const llvm::CallBase *call = llvm::dyn_cast<llvm::CallBase>(user);
        if (!call) continue;

        // llvm::errs() << call->getFunction()->getName() << "\n";
        // Check if this instr's parent exists in the non-LTO version.
        if (llvm::Function *f = module.getFunction(call->getFunction()->getName()))
            return CallerInfo { f, call->getFunction(), call };

        // ..if it doesn't we move up:

    }
    return {};
}

/*
 * Given a non LTO call and the operation that is called within,
 * identify how the former's arguments make its way into the latter.
*/
void PrimitiveIDPass::identifyArguments(llvm::Module& module, const CallerInfo info, const Operation operation) {
    std::unordered_map<OArgumentType, unsigned int> operationArg2ParamIndex;

    auto &[nonLTOF, ltoF, ltoOpCall] = info;

    for (size_t i=0; i < ltoOpCall->arg_size(); i++) {
        const llvm::Value *operand = ltoOpCall->getArgOperand(i);

        // The trivial case would be that the operation call uses ltoF's parameters directly:
        if (const llvm::Argument *arg = llvm::dyn_cast<llvm::Argument>(operand)) {
            operationArg2ParamIndex[operation.arguments[i]] = arg->getArgNo();
            continue;
        }

        // ..the rest is going to require value flow and AA...

        // Our operation may directly reference a function. This is only acceptable if
        // the function is available in the non-LTO module.
        if (const llvm::Function *f = llvm::dyn_cast<llvm::Function>(operand)) {
            if (!module.getFunction(f->getName())) {
                findCommonFunction(module, f);
            }
        }

    }
}

/*
 * Given the non-LTO module and an LTO function, identify a function that captures the current function's
 * parameters, is not intrinsic, and exists in both translation units.
*/
const llvm::SmallVector<const llvm::Function*, 4> PrimitiveIDPass::findCommonFunction(
    llvm::Module &module, const llvm::Function *f) const {

    llvm::SmallVector<const llvm::Function*, 4> functions;

    for (const llvm::BasicBlock &bb : *f) {
        for (const llvm::Instruction &instr : bb) {
            if (const llvm::CallBase *call = llvm::dyn_cast<llvm::CallBase>(&instr)) {
                const llvm::Function *f = call->getCalledFunction();

                // For regular functions, we ignore
                //   intrinsics
                //   functions that don't exist in both modules (or is intrinsic in non-lto)
                //   any function with allockind
                //   any function that does not take the cur func's param as an arg.  
                if (const llvm::Function *f = call->getCalledFunction()) {
                    if (f->isIntrinsic()) continue;
                    
                    const llvm::Function *nonLTOF = module.getFunction(f->getName());
                    if (!nonLTOF || nonLTOF->isDeclaration()) continue;

                    if (f->hasFnAttribute(llvm::Attribute::AttrKind::AllocKind)) continue;

                    // TODO: args needs value flow or aa probably..
                }

                // Next, we check to see if this call instruction is in the unwind path:
                if (isEHNBlock(call->getParent())) continue;

                functions.push_back(f);
                llvm::errs() << *call << "\n";
            }
        }
    }

    return functions;
}

/*
 * Returns bool indicating that the given call instruction is either in an EH path,
 * stems from a negative comparison branch, or is in an unreachable block.
*/
bool PrimitiveIDPass::isEHNBlock(const llvm::BasicBlock *block) const {
    const llvm::Instruction *terminator = block->getTerminator();

    if (block->isEHPad() || terminator->getOpcode() == llvm::Instruction::Unreachable)
        return true;

    // For our predecessors, we check to see if this is the neg cond branch
    // or if we're in an unwind path.
    unsigned int ehnPredecessorNum = 0;
    for (const llvm::BasicBlock *p : llvm::predecessors(block)) {
        const llvm::Instruction *pTerm = p->getTerminator();

        if (const llvm::BranchInst *branchInst = llvm::dyn_cast<llvm::BranchInst>(pTerm)) {
            if (branchInst->isConditional() && branchInst->getSuccessor(1) == block) {
                ehnPredecessorNum++;
                continue;
            }
        }

    }

    if (ehnPredecessorNum == llvm::pred_size(block)) 
        return true;

    return false;
}

char PrimitiveIDPass::ID = 0;
static llvm::RegisterPass<PrimitiveIDPass> X("primitive-id", "PrimitiveIDPass", true, true);
