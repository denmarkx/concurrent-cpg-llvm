#include "TestBase.h"
#include "program/ProgramAnalysis.h"
#include "program/OperationSummary.h"
#include "andersen/PointsToAnalysis.h"
#include "analysis/ThreadResolver.h"
#include "analysis/SyncModel.h"
#include "analysis/MHParallel.h"
#include "analysis/MemoryModel.h"
#include "llvm/ADT/ArrayRef.h"

int main() {
    OperationIndex index("../profiles/posix");
    const ProgramAnalysis &p = loadFile("../tests/candidate_tests/ir/memory_model.ll", index);
    promoteWrappers(index, p);
    PointsToAnalysis pta(p, index);
    pta.run();

    std::vector<SyncEvent> syncEvents = buildSyncEvents(p, pta, index);
    ThreadResolver t(p, pta, index, syncEvents);
    t.run();

    MemoryModel mm(p, pta, t, index, syncEvents);
    mm.run();

    uint32_t first = storeTo("main", "x");
    uint32_t during = storeTo("main", "x", 1);
    uint32_t wRead = instID("worker", "v");
    uint32_t wWrite = storeTo("worker", "x");
    uint32_t afterJoin = instID("main", "r");

    assert(mm.mustHappenBeforeInstr(first, wRead));
    assert(mm.mustHappenBeforeInstr(wWrite, afterJoin));
    assert(!mm.mustHappenBeforeInstr(during, wWrite));
    assert(!mm.mustHappenBeforeInstr(wWrite, during));
    return 0;
}
