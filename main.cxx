#include "analysis/AnalysisRun.h"
#include "analysis/MemoryModelRelations.h"
#include "parsing/GraphParserPass.h"
#include "parsing/Neo4jBuilder.h"
#include "graph/base/NodeManager.h"
#include "subgraph/SubgraphManager.h"
#include "util/Debug.h"
#include "llvm/IR/LegacyPassManager.h"
#include "llvm/IRReader/IRReader.h"
#include "llvm/Support/SourceMgr.h"
#include "llvm/IR/LLVMContext.h"
#include <memory>

int main() {
    llvm::LLVMContext ctx;
    llvm::SMDiagnostic error;
    
    std::unique_ptr<llvm::Module> module = llvm::parseIRFile("files/sem_test.ll", error, ctx);

    if (!module) {
        error.print("", llvm::errs());
        return 0;
    }

    NodeManager *nodeMgr = new NodeManager();
    SubgraphManager *subgraphMgr = new SubgraphManager();

    llvm::legacy::PassManager PM;
    // PM.add(new GraphParserPass(*nodeMgr));
    // PM.add(new ControlFlowGraph(*nodeMgr, *subgraphMgr));
    PM.run(*module);

    AnalysisRun run(*module);

    for (const auto &x : run.races())
        WARN("RACE [Flags={}]: {}", x.flags, x.where);
    for (const auto &x : run.atomicity())
        WARN("ATOMICITY [Flags={}]: {}", x.flags, x.where);

    // MayRelations mr(analysis, _pts, res, memory, syncEvents, ls.getAccesses());
    // mr.run();

    // Neo4jBuilder builder = Neo4jBuilder("neo4j", "00000000");
    // builder.persist(*nodeMgr, *subgraphMgr);
    return 0;
}
