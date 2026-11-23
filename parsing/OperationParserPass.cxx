#include "OperationParserPass.h"

#include "graph/nodes/CallBaseNode.h"
#include "llvm/Demangle/Demangle.h"
#include "llvm/IR/User.h"

bool OperationParserPass::runOnModule(llvm::Module &m) {
    std::string test = llvm::rustDemangle("_RINvNtNtCsle0CjmPo1W9_3std6thread9functions5spawnNCNvCs1ZQ7WksYxcw_6thread4main0uEBP_");
    // TODO: on completeness, this won't hold for polymorphic funcs.
    // TODO: and a proper demangler that can actually get generics in accordance to the RFC is the most obvious choice here.
    std::string op = test.substr(test.find_last_of('<')+1, test.size() - 1 - test.find_last_of('<') - 5);
    llvm::errs() << test << "\n";

    // https://doc.rust-lang.org/src/std/thread/functions.rs.html#125
    // the retval here is actually a JoinHandle<T> (which can be an sret)
    // and subsequent parameter(s) are the data passed into the closure.
    llvm::Function* cb = m.getFunction(
        "_RINvNtNtCsle0CjmPo1W9_3std6thread9functions5spawnNCNvCs1ZQ7WksYxcw_6thread4main0uEBP_");

    const llvm::CallBase *c = llvm::dyn_cast<llvm::CallBase>(*cb->users().begin());
    _nodeMgr.registerOperation(c, OperationKind::THREAD_SPAWN);

    // problem is that the allocated ptr for the joinhandle is copied
    // and then gets moved into the join function call.
    // so perhaps andersen would be good to use for that.
    // as far as im concerned at least right now is just bullshitting it
    llvm::Function *join = m.getFunction(
        "_RNvMs0_NtNtCsle0CjmPo1W9_3std6thread11join_handleINtB5_10JoinHandleuE4joinCs1ZQ7WksYxcw_6thread");
    const llvm::CallBase *joinCall = llvm::dyn_cast<llvm::CallBase>(*join->users().begin());

    // for (const auto &f : m) {
    //     if (llvm::rustDemangle(f.getName().str()) == op) {
    //         llvm::errs() << *c->getArgOperand(0) << "\n";
    //         llvm::errs() << *c->getArgOperand(1) << "\n";
    //         llvm::errs() << test << "\n";
    //         llvm::errs() << op << "\n";
    //         break;
    //     }
    // }

    return false;
}


char OperationParserPass::ID = 0;
static llvm::RegisterPass<OperationParserPass> X("op-parse", "OperationParserPass", true, true);
