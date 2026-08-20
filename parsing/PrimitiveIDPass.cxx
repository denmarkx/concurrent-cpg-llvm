#include "PrimitiveIDPass.h"

#include "llvm/ADT/StringRef.h"
#include "llvm/IR/Attributes.h"
#include "llvm/IR/InstrTypes.h"
#include "llvm/IR/User.h"
#include "llvm/Support/FileSystem.h"
#include "llvm/Support/raw_ostream.h"
#include <system_error>

bool PrimitiveIDPass::runOnModule(llvm::Module &module) {
    // Look for any direct instances of the operations in the regular module.
    for (const auto &[k, op] : OperationLookupTable) {
        llvm::Function *opFunc = module.getFunction(k);
        if (!opFunc) continue;

        PrimitiveInfo::addOperationAttribute(opFunc, op);
    }

    // Look for any instances of the operations in the LTO module.
    for (const auto &[k, attr] : OperationLookupTable) {
        const llvm::Function *ltoFunction = _lto->getFunction(k);
        if (!ltoFunction) continue;

        llvm::Function *f = findNonLTOCaller(module, ltoFunction);
        if (f)
            llvm::errs() << "found in: " << f->getName() << "\n";
    //     PrimitiveInfo::addOperationAttribute(f, attr);
    }

    std::error_code error;
    llvm::raw_fd_ostream fs("out.ll", error, llvm::sys::fs::OpenFlags::OF_None);
    module.print(fs, nullptr);
    return true;
}

llvm::Function* PrimitiveIDPass::findNonLTOCaller(llvm::Module &module, const llvm::Function *function) const {
    for (const llvm::User *user : function->users()) {
        const llvm::CallBase *call = llvm::dyn_cast<llvm::CallBase>(user);
        if (!call) continue;

        // llvm::errs() << call->getFunction()->getName() << "\n";
        // Check if this instr's parent exists in the non-LTO version.
        if (llvm::Function *f = module.getFunction(call->getFunction()->getName())) {
            llvm::errs() << f->getName() << "\n";
            return f;
        }

        // ..if it doesn't we move up:

    }
    return nullptr;
}


/*
 * Returns boolean indicating that the given function 
 * name is a declaration on the non-LTO module.
*/
bool PrimitiveIDPass::isDeclaration(llvm::Module &module, llvm::StringRef name) const {

}

char PrimitiveIDPass::ID = 0;
static llvm::RegisterPass<PrimitiveIDPass> X("primitive-id", "PrimitiveIDPass", true, true);
