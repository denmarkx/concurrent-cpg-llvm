#include "TestBase.h"
#include "program/ProgramAnalysis.h"
#include "program/OperationSummary.h"
#include "andersen/PointsToAnalysis.h"
#include "analysis/ThreadResolver.h"
#include "analysis/SyncModel.h"
#include "llvm/ADT/ArrayRef.h"

int main() {
    OperationIndex index("../profiles/posix");
    const ProgramAnalysis &p = loadFile("../tests/candidate_tests/ir/threads.ll", index);
    promoteWrappers(index, p);
    PointsToAnalysis pta(p, index);
    pta.run();

    std::vector<SyncEvent> syncEvents = buildSyncEvents(p, pta, index);
    ThreadResolver t(p, pta, index, syncEvents);
    t.run();

    // main, worker, looper
    assert(t.getAllThreads().size() == 3);

    const auto thread0 = t.getAllThreads()[0];
    assert(thread0.site == ~0u);
    assert(thread0.entries.size() == 1);
    assert(thread0.entries[0] == funcID("main"));

    llvm::ArrayRef<uint32_t> w = t.getSpawnedAt(instID("main", "c1"));
    llvm::ArrayRef<uint32_t> l = t.getSpawnedAt(instID("main", "c2"));
    assert(w.size() == 1);
    assert(l.size() == 1);

    const Thread &worker = t.getAllThreads()[w[0]];
    const Thread &looper = t.getAllThreads()[l[0]];
    assert(worker.m == Count::One);
    assert(looper.m == Count::W);

    return 0;
}
