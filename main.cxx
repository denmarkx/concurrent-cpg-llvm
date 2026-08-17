#include "parsing/GraphParserPass.h"
#include "parsing/Neo4jBuilder.h"
#include "subgraph/ControlFlowGraph.h"
#include "graph/base/NodeManager.h"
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

    NodeManager *nodeMgr = new NodeManager();

    llvm::legacy::PassManager PM;
    PM.add(new GraphParserPass(*nodeMgr));
    PM.add(new ControlFlowGraph(*nodeMgr));
    PM.add(new Neo4jBuilder("neo4j", "00000000", *nodeMgr));
    PM.run(*module);
    return 0;
}
