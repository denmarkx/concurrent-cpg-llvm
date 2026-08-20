#include "PrimitiveIDPass.h"
#include "parsing/PrimitiveParsingInfo.h"

#include "llvm/ADT/StringRef.h"
#include "llvm/IR/Attributes.h"
#include "llvm/IR/InstrTypes.h"
#include "llvm/IR/User.h"
#include "llvm/Support/FileSystem.h"
#include "llvm/Support/raw_ostream.h"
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
        if (callInfo)
            identifyArguments(*callInfo, operation);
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
void PrimitiveIDPass::identifyArguments(const CallerInfo info, const Operation operation) {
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
    }
}

/*
 * Returns boolean indicating that the given function 
 * name is a declaration on the non-LTO module.
*/
bool PrimitiveIDPass::isDeclaration(llvm::Module &module, llvm::StringRef name) const {

}

char PrimitiveIDPass::ID = 0;
static llvm::RegisterPass<PrimitiveIDPass> X("primitive-id", "PrimitiveIDPass", true, true);
