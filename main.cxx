#include "parsing/GraphParserPass.h"
#include "parsing/Neo4jBuilder.h"
#include "parsing/PrimitiveIDPass.h"
#include "subgraph/ControlFlowGraph.h"
#include "graph/base/NodeManager.h"
#include "subgraph/SubgraphManager.h"
#include "llvm/IR/LegacyPassManager.h"
#include "llvm/IRReader/IRReader.h"
#include "llvm/Support/SourceMgr.h"
#include "llvm/IR/LLVMContext.h"
#include <memory>

int main() {
    llvm::LLVMContext ctx;
    llvm::SMDiagnostic error;
    
    std::unique_ptr<llvm::Module> module = llvm::parseIRFile("files/thread.ll", error, ctx);
    std::unique_ptr<llvm::Module> lto = llvm::parseIRFile("files/thread_lto.ll", error, ctx);
    
    if (!module || !lto) {
        error.print("", llvm::errs());
        return 0;
    }

    NodeManager *nodeMgr = new NodeManager();
    SubgraphManager *subgraphMgr = new SubgraphManager();

    llvm::legacy::PassManager PM;
    PM.add(new PrimitiveIDPass(*lto));
    // PM.add(new GraphParserPass(*nodeMgr));
    // PM.add(new ControlFlowGraph(*nodeMgr, *subgraphMgr));
    PM.run(*module);

    Neo4jBuilder builder = Neo4jBuilder("neo4j", "00000000");
    // builder.persist(*nodeMgr, *subgraphMgr);
    return 0;
}
