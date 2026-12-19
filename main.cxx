#include "analysis/AtomicCandidates.h"
#include "analysis/Lockset.h"
#include "analysis/MemoryModel.h"
#include "analysis/SyncModel.h"
#include "analysis/ThreadResolver.h"
#include "analysis/RaceCandidates.h"
#include "analysis/MHParallel.h"
#include "andersen/PointsToAnalysis.h"
#include "parsing/GraphParserPass.h"
#include "parsing/Neo4jBuilder.h"
#include "program/OperationSummary.h"
#include "program/ProgramAnalysis.h"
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
    
    std::unique_ptr<llvm::Module> module = llvm::parseIRFile("files/atomic_test_b.ll", error, ctx);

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

    ProgramAnalysis analysis;
    analysis.index(*module);

    OperationIndex index("test.yaml");
    for (const llvm::Function &f : *module) {
        auto x = index.lookup(f);
        if (x) {
            llvm::errs() << "found: " << f.getName() << "\n";
        } else {
            llvm::errs() << "unknown: " << f.getName() << "\n";
        }
    }

    PointsToAnalysis _pts(analysis, index);
    _pts.run();

    llvm::errs() << _pts.spawns.size() << "\n";
    for (const SpawnInfo &s : _pts.spawns) {
        llvm::errs() << "site = " << s.site << "\n";
        llvm::errs() << "evt = " << (int)s.event->event << "\n";
        llvm::errs() << "data = " << s.data << "\n";
        llvm::errs() << "routines = " << s.routines[0]->getName() << "\n";
    }

    std::vector<SyncEvent> syncEvents = buildSyncEvents(analysis, _pts, index);

    ThreadResolver res(analysis, _pts, index, syncEvents);
    res.run();

    MHParallel mhp(analysis, _pts, res, syncEvents);
    mhp.run();

    Lockset ls(analysis, _pts, res, syncEvents);
    ls.run();

    MemoryModel memory(analysis, _pts, res, index, syncEvents);
    memory.run();

    findRaces(analysis, _pts, ls.getAccesses(), memory, mhp);

    findViolations(analysis, _pts, ls.getAccesses(), memory, syncEvents, mhp);

    // Neo4jBuilder builder = Neo4jBuilder("neo4j", "00000000");
    // builder.persist(*nodeMgr, *subgraphMgr);
    return 0;
}
