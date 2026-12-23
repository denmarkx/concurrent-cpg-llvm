#include "TestBase.h"
#include "analysis/AtomicCandidates.h"
#include "analysis/Lockset.h"
#include "analysis/RaceCandidates.h"
#include "analysis/SharedObjects.h"
#include "program/ProgramAnalysis.h"
#include "program/OperationSummary.h"
#include "andersen/PointsToAnalysis.h"
#include "analysis/ThreadResolver.h"
#include "analysis/SyncModel.h"
#include "analysis/MHParallel.h"
#include "analysis/MemoryModel.h"

#include <yaml-cpp/yaml.h>

int main(int argc, char **argv) {
    std::string program_file = std::string(argv[1]);
    std::string program_name = program_file.substr(0, program_file.size()-3);
    llvm::errs() << program_name << "\n";

    OperationIndex index("../profiles/posix");
    const ProgramAnalysis &p = loadFile("../tests/c/" + program_file);
    promoteWrappers(index, p);
    PointsToAnalysis pta(p, index);
    pta.run();

    std::vector<SyncEvent> syncEvents = buildSyncEvents(p, pta, index);
    ThreadResolver t(p, pta, index, syncEvents);
    t.run();

    MemoryModel mm(p, pta, t, index, syncEvents);
    mm.run();

    MHParallel mhp(p, pta, t, syncEvents);
    mhp.run();

    Lockset ls(p, pta, t, syncEvents, index);
    ls.run();

    llvm::BitVector sharedObjs = computeSharedObjects(p, pta, syncEvents);

    auto races = findRaces(p, pta, ls.getAccesses(), mm, mhp, sharedObjs);
    
    auto atomicity = findViolations(p, pta, ls.getAccesses(), mm, syncEvents, mhp, sharedObjs);

    YAML::Node data = YAML::LoadFile("../tests/CResults.yaml");
    const auto &x = data[program_name];
    unsigned int numRaces = x["races"].as<unsigned int>();
    unsigned int numAtomicity = x["atomicity"].as<unsigned int>();

    assertf(races.size() == numRaces, "real ({}) != reported ({})", numRaces, races.size());
    assertf(atomicity.size() == numAtomicity, "real ({}) != reported ({})", numAtomicity, atomicity.size());
    return 0;
}
