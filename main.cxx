#include "analysis/AnalysisRun.h"
#include "graph/export/GraphExport.h"
#include "parsing/GraphParserPass.h"
#include "program/ModuleLoader.h"
#include "graph/base/NodeManager.h"
#include "subgraph/SubgraphManager.h"
#include "util/Debug.h"
#include "llvm/IR/LegacyPassManager.h"
#include "llvm/IRReader/IRReader.h"
#include "llvm/Support/SourceMgr.h"
#include "llvm/IR/LLVMContext.h"

int main(int argc, char** argv) {
    llvm::LLVMContext ctx;
    llvm::SMDiagnostic error;
    
    auto module = loadModules(argv[1], ctx);

    if (!module) {
        error.print("", llvm::errs());
        return 0;
    }

    // NodeManager *nodeMgr = new NodeManager();
    // SubgraphManager *subgraphMgr = new SubgraphManager();
    AnalysisRun run(*module);
    GraphExport graph(run);
    graph.exportGraph();

    // llvm::legacy::PassManager PM;
    // PM.add(new GraphParserPass(*nodeMgr));
    // // PM.add(new ControlFlowGraph(*nodeMgr, *subgraphMgr));
    // PM.run(*module);
    return 0;


    for (const auto &x : run.races())
        if (x.ffi)
            WARN("RACE [Flags={}, FFI]: {}", x.flags, x.where);
        else
            WARN("RACE [Flags={}]: {}", x.flags, x.where);

    for (const auto &x : run.atomicity())
        if (x.ffi)
            WARN("ATOMICITY [Flags={}, FFI]: {}", x.flags, x.where);
        else 
            WARN("ATOMICITY [Flags={}]: {}", x.flags, x.where);

    for (const auto &x : run.deadlocks())
        if (x.ffi)
            WARN("ATOMICITY [Flags={}, FFI]: {}", x.flags, x.where);
        else 
            WARN("ATOMICITY [Flags={}]: {}", x.flags, x.where);

    // MayRelations mr(analysis, _pts, res, memory, syncEvents, ls.getAccesses());
    // mr.run();

    // Neo4jBuilder builder = Neo4jBuilder("neo4j", "00000000");
    // builder.persist(*nodeMgr, *subgraphMgr);
    return 0;
}
