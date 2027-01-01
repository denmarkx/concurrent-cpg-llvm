#include "TestBase.h"
#include "program/ProgramAnalysis.h"
#include "program/OperationSummary.h"
#include "andersen/PointsToAnalysis.h"
#include "analysis/ThreadResolver.h"
#include "analysis/SyncModel.h"
#include "llvm/ADT/ArrayRef.h"

int main() {
    OperationIndex index("../profiles/posix");
    const ProgramAnalysis &p = loadFile("../tests/candidate_tests/ir/sync.ll", index);
    promoteWrappers(index, p);
    PointsToAnalysis pta(p, index);
    pta.run();

    std::vector<SyncEvent> syncEvents = buildSyncEvents(p, pta, index);
    ThreadResolver t(p, pta, index, syncEvents);
    t.run();

    for (size_t k=1; k < syncEvents.size(); k++)
        assert(syncEvents[k-1].instr < syncEvents[k].instr);

    // lock no wrapper
    llvm::ArrayRef<SyncEvent> l1 = getEventsAt(syncEvents, instID("main", "l1"));
    const std::set<std::string> m = {"m"};
    assert(l1.size() == 1);
    assert(l1[0].kind == SyncKind::LOCK);
    assert(sites(pta, l1[0].locations) == m);

    // lock wrapper
    llvm::ArrayRef<SyncEvent> l2 = getEventsAt(syncEvents, instID("main", "l2"));
    assert(l2.size() == 1);
    assert(l2[0].kind == SyncKind::LOCK);
    assert(l2[0].op->fromWrapper);
    assert(sites(pta, l2[0].locations) == m);
    assert(getEventsAt(syncEvents, instID("lock_w", "r")).empty());

    // spawn
    const std::set<std::string> tHandle = {"t"};

    llvm::ArrayRef<SyncEvent> c = getEventsAt(syncEvents, instID("main", "c"));
    assert(c.size() == 1);
    assert(c[0].kind == SyncKind::SPAWN);
    assert(sites(pta, c[0].locations) == tHandle);

    // join
    llvm::ArrayRef<SyncEvent> j = getEventsAt(syncEvents, instID("main", "j"));
    assert(j.size() == 1);
    assert(j[0].kind == SyncKind::JOIN);
    assert(sites(pta, j[0].locations) == tHandle);

    return 0;
}
