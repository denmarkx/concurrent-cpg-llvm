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
#include "llvm/ADT/StringRef.h"
#include "llvm/ADT/StringSwitch.h"

#include <cctype>
#include <yaml-cpp/yaml.h>

std::string getTestDirFromProfile(llvm::StringRef str) {
    std::string l = str.lower();
    return llvm::StringSwitch<std::string>(l)
        .Case("posix", "c")
        .Default(l);
}

std::string getResultFileFromTestDir(llvm::StringRef str) {
    std::string l = str.lower();
    l[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(l[0])));
    return l + "Results.yaml";
}

int main(int argc, char **argv) {
    std::string program_file = std::string(argv[1]);
    std::string profile = std::string(argv[2]);
    std::string test_lang = getTestDirFromProfile(argv[2]);

    std::string program_name = program_file.substr(0, program_file.size()-3);

    OperationIndex index("../profiles/" + profile);
    llvm::errs() << (_m != nullptr) << "\n";

    const ProgramAnalysis &p = loadFile(
        "../tests/" + test_lang + "/" + program_file, index);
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

    YAML::Node data = YAML::LoadFile("../tests/" + getResultFileFromTestDir(test_lang));
    const auto &x = data[program_name];
    unsigned int numRaces = x["races"].as<unsigned int>();
    unsigned int numAtomicity = x["atomicity"].as<unsigned int>();

    assertf(races.size() == numRaces, "real ({}) != reported ({})", numRaces, races.size());
    assertf(atomicity.size() == numAtomicity, "real ({}) != reported ({})", numAtomicity, atomicity.size());
    return 0;
}
