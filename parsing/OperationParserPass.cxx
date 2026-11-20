#include "OperationParserPass.h"

#include <ranges>

#include "graph/nodes/CallBaseNode.h"
#include "llvm/Demangle/Demangle.h"

bool OperationParserPass::runOnModule(llvm::Module &m) {
    std::string test = llvm::rustDemangle("_RINvNtNtCs7dz5ZklJ0d7_3std6thread9functions5spawnNCNvCs1ZQ7WksYxcw_6thread4main0uEBP_");
    // TODO: on completeness, this won't hold for polymorphic funcs.
    // TODO: and a proper demangler that can actually get generics in accordance to the RFC is the most obvious choice here.
    std::string op = test.substr(test.find_last_of('<')+1, test.size() - 1 - test.find_last_of('<') - 5);

    llvm::Function* cb = m.getFunction(
        "_RINvNtNtCs7dz5ZklJ0d7_3std6thread9functions5spawnNCNvCs1ZQ7WksYxcw_6thread4main0uEBP_");

    for (const auto &f : m) {
        if (llvm::rustDemangle(f.getName().str()) == op) {
            const llvm::CallBase *c = llvm::dyn_cast<llvm::CallBase>(*cb->users().begin());
            llvm::errs() << **c->args().begin() << "\n";

            llvm::errs() << test << "\n";
            llvm::errs() << op << "\n";
            break;
        }
    }

    return false;
}


char OperationParserPass::ID = 0;
static llvm::RegisterPass<OperationParserPass> X("op-parse", "OperationParserPass", true, true);
