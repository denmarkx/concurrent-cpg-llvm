#include "analysis/AtomicCandidates.h"
#include "analysis/Lockset.h"
#include "analysis/MemoryModel.h"
#include "analysis/MemoryModelRelations.h"
#include "analysis/SharedObjects.h"
#include "analysis/SyncModel.h"
#include "analysis/ThreadResolver.h"
#include "analysis/RaceCandidates.h"
#include "analysis/MHParallel.h"
#include "andersen/PointsToAnalysis.h"
#include "parsing/GraphParserPass.h"
#include "parsing/Neo4jBuilder.h"
#include "program/AtomicNormalization.h"
#include "program/ModuleLoader.h"
#include "program/OperationSummary.h"
#include "program/ProgramAnalysis.h"
#include "subgraph/ControlFlowGraph.h"
#include "graph/base/NodeManager.h"
#include "subgraph/SubgraphManager.h"
#include "llvm/ADT/BitVector.h"
#include "llvm/IR/LegacyPassManager.h"
#include "llvm/IRReader/IRReader.h"
#include "llvm/Support/SourceMgr.h"
#include "llvm/IR/LLVMContext.h"
#include <memory>

int main(int argc, char** argv) {
    llvm::LLVMContext ctx;
    llvm::SMDiagnostic error;
    
    auto module = loadModules(argv[1], ctx);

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

    OperationIndex index("profiles/rust,profiles/posix");

    inlineAtomicHelpers(*module, index);

    ProgramAnalysis analysis;
    analysis.index(*module);

    promoteWrappers(index, analysis);

    PointsToAnalysis _pts(analysis, index);
    _pts.run();

    std::vector<SyncEvent> syncEvents = buildSyncEvents(analysis, _pts, index);

    ThreadResolver res(analysis, _pts, index, syncEvents);
    res.run();

    MHParallel mhp(analysis, _pts, res, syncEvents);
    mhp.run();

    Lockset ls(analysis, _pts, res, syncEvents, index);
    ls.run();

    MemoryModel memory(analysis, _pts, res, index, syncEvents);
    memory.run();

    llvm::BitVector sharedObjs = computeSharedObjects(analysis, _pts, syncEvents);

    findRaces(analysis, _pts, ls.getAccesses(), memory, mhp, sharedObjs);

    findViolations(analysis, _pts, ls.getAccesses(), memory, syncEvents, mhp, sharedObjs);

    MayRelations mr(analysis, _pts, res, memory, syncEvents, ls.getAccesses());
    mr.run();

    // Neo4jBuilder builder = Neo4jBuilder("neo4j", "00000000");
    // builder.persist(*nodeMgr, *subgraphMgr);
    return 0;
}
