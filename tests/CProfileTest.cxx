#include "TestBase.h"
#include "analysis/AtomicCandidates.h"
#include "analysis/Lockset.h"
#include "analysis/RaceCandidates.h"
#include "program/ProgramAnalysis.h"
#include "program/OperationSummary.h"
#include "andersen/PointsToAnalysis.h"
#include "analysis/ThreadResolver.h"
#include "analysis/SyncModel.h"
#include "analysis/MHParallel.h"
#include "analysis/MemoryModel.h"

#include <yaml-cpp/yaml.h>

int main(int argc, char **argv) {
    llvm::errs() << argc << "\n";
    llvm::errs() << argc << "\n";
    llvm::errs() << argv[0] << "\n";
    llvm::errs() << argv[1] << "\n";
    std::string program_file = std::string(argv[1]);
    std::string program_name = program_file.substr(0, program_file.size()-3);
    llvm::errs() << program_name << "\n";

    const ProgramAnalysis &p = loadFile("../tests/c/" + program_file);
    OperationIndex index("../test.yaml", p);
    PointsToAnalysis pta(p, index);
    pta.run();

    std::vector<SyncEvent> syncEvents = buildSyncEvents(p, pta, index);
    ThreadResolver t(p, pta, index, syncEvents);
    t.run();

    MemoryModel mm(p, pta, t, index, syncEvents);
    mm.run();

    MHParallel mhp(p, pta, t, syncEvents);
    mhp.run();

    Lockset ls(p, pta, t, syncEvents);
    ls.run();

    auto races = findRaces(p, pta, ls.getAccesses(), mm, mhp);
    
    auto atomicity = findViolations(p, pta, ls.getAccesses(), mm, syncEvents, mhp);

    YAML::Node data = YAML::LoadFile("../tests/CResults.yaml");
    const auto &x = data[program_name];
    unsigned int numRaces = x["races"].as<unsigned int>();
    unsigned int numAtomicity = x["atomicity"].as<unsigned int>();

    assertf(races.size() == numRaces, "real ({}) != reported ({})", races.size(), numRaces);
    assertf(atomicity.size() == numAtomicity, "real ({}) != reported ({})", atomicity.size(), numAtomicity);
    return 0;
}
