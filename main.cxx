#include "parsing/GraphParserPass.h"
#include "subgraph/ControlFlowGraph.h"
#include "llvm/IR/LegacyPassManager.h"
#include "llvm/IRReader/IRReader.h"
#include "llvm/Support/SourceMgr.h"
#include "llvm/IR/LLVMContext.h"
#include <memory>

int main() {
    llvm::LLVMContext ctx;
    llvm::SMDiagnostic error;
    
    std::unique_ptr<llvm::Module> module = llvm::parseIRFile("files/simple.ll", error, ctx);
    
    if (!module) {
        error.print("", llvm::errs());
        return 0;
    }

    llvm::legacy::PassManager PM;
    PM.add(new GraphParserPass());
    PM.add(new ControlFlowGraph());
    PM.run(*module);
    return 0;
}