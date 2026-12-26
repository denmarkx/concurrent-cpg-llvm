#include "AnalysisRun.h"
#include "analysis/AtomicCandidates.h"
#include "analysis/SharedObjects.h"
#include "program/AtomicNormalization.h"
#include "analysis/RaceCandidates.h"

AnalysisRun::AnalysisRun(llvm::Module &m) {
    _index = std::make_unique<OperationIndex>("profiles/posix");
    inlineAtomicHelpers(m, *_index);

    _p = std::make_unique<ProgramAnalysis>();
    _p->index(m);

    promoteWrappers(*_index, *_p);

    _pta = std::make_unique<PointsToAnalysis>(*_p, *_index);
    _pta->run();

    _syncEvents = std::move(buildSyncEvents(*_p, *_pta, *_index));

    _threads = std::make_unique<ThreadResolver>(*_p, *_pta, *_index, _syncEvents);
    _threads->run();

    _mhp = std::make_unique<MHParallel>(*_p, *_pta, *_threads, _syncEvents);
    _mhp->run();

    _ls = std::make_unique<Lockset>(*_p, *_pta, *_threads, _syncEvents, *_index);
    _ls->run();

    _mm = std::make_unique<MemoryModel>(*_p, *_pta, *_threads, *_index, _syncEvents);
    _mm->run();

    _shared = std::move(computeSharedObjects(*_p, *_pta, _syncEvents));
}

std::vector<Finding> AnalysisRun::races() const {
    std::vector<Finding> out;

    auto candidates = findRaces(*_p, *_pta, _ls->getAccesses(), *_mm, *_mhp, _shared);
    for (size_t i=0; i < candidates.size(); i++) {
        const RaceCandidate &r = candidates[i];
        Finding f{FindingType::RACE, i};

        std::string pa = position(r.a);
        std::string pb = position(r.b);
        f.where = pa < pb ? pa + " <-> " + pb : pb + " <-> " + pa;
        out.push_back(f);
    }

    return out;
}

std::vector<Finding> AnalysisRun::atomicity() const {
    std::vector<Finding> out;

    auto candidates = findViolations(*_p, *_pta, _ls->getAccesses(),
        *_mm, _syncEvents, *_mhp, _shared);

    for (size_t i=0; i < candidates.size(); i++) {
        const AtomicCandidate &a = candidates[i];
        Finding f{FindingType::ATOMICITY, i};
        f.where = position(a.first) + " .. " + position(a.second) + " / " + position(a.other);
        out.push_back(f);
    }
    return out;
}

std::vector<Finding> AnalysisRun::deadlocks() const {
    std::vector<Finding> out;
    return out;
}
