#pragma once

#include "analysis/Lockset.h"
#include "analysis/MemoryModel.h"
#include "analysis/MHParallel.h"
#include "analysis/Ownership.h"
#include "analysis/ThreadResolver.h"
#include "andersen/PointsToAnalysis.h"
#include "program/ProgramAnalysis.h"
#include "util/Debug.h"
#include "llvm/ADT/BitVector.h"
#include <algorithm>
#include <cstdint>
#include <utility>

struct RaceCandidate {
    uint32_t a;
    uint32_t b;
    uint32_t objId;
    uint32_t accA = ~0u;
    uint32_t accB = ~0u;
};

inline bool overlaps(const PointsToAnalysis &pta, const Access &a, const Access &b, uint32_t objId) {
    const PtsObj &obj = pta.objs[objId];

    if (obj.kind == ObjectKind::UNIVERSAL)
        return true;

    llvm::SmallVector<uint64_t, 8> xs, ys;
    for (const auto &[off, loc] : obj.fields) {
        if (a.locations.test(loc))
            xs.push_back(pta.locs[loc].offset);
        if (b.locations.test(loc))
            ys.push_back(pta.locs[loc].offset);
    }

    for (uint64_t x : xs) {
        for (uint64_t y : ys) {
            if (x < y + b.size && y < x + a.size)
                return true;
        }
    }

    return false;
}

inline std::vector<RaceCandidate> findRaces(const ProgramAnalysis &p, const PointsToAnalysis &pta, const Accesses &acc, const MemoryModel &mm,
    const MHParallel &mhp, const llvm::BitVector &shared, const ThreadResolver *tr = nullptr, const Ownership *ownership = nullptr) {
    std::vector<RaceCandidate> out;
    llvm::DenseSet<std::pair<uint32_t, uint32_t>> seen;
    llvm::DenseSet<std::pair<uint32_t, uint32_t>> serial;

    for (const auto &[obj, idx] : acc.getByObject()) {
        if (!shared.test(obj))
            continue;

        if (pta.objs[obj].kind == ObjectKind::UNIVERSAL)
            continue;

        for (size_t i=0; i < idx.size(); i++) {
            for (size_t j=i; j < idx.size(); j++) {
                const Access &a = acc[idx[i]];
                const Access &b = acc[idx[j]];
                DEBUG("a = {}", *p.getInstructions()[a.instr]);
                DEBUG("b = {}", *p.getInstructions()[b.instr]);

                // Per C11/RC11, two atomics cannot be in a data race.
                if (a.atomic && b.atomic)
                    continue;

                if (!a.isWrite && !b.isWrite) {
                    DEBUG("!a is write and !b is write\n");
                    continue;
                }

                if (!overlaps(pta, a, b, obj))
                    continue;

                if (ownership && (ownership->isOwned(a.instr) || ownership->isOwned(b.instr)))
                    continue;

                uint32_t x = std::min(a.instr, b.instr);
                uint32_t y = std::max(a.instr, b.instr);

                if (seen.contains({x, y}) || serial.contains({x, y}))
                    continue;

                if (!mhp.mhp(a.instr, b.instr)) {
                    serial.insert({x, y});
                    DEBUG("not mhp\n");
                    continue;
                }

                // check if two lock sets exclude each other when some lock is held by both
                // AND at least one lock holds it exclusively.
                if (excludesInThreads(a, b, tr, mhp)) {
                    seen.insert({x, y});
                    WARN("COMMON LOCK\n");
                    continue;
                }

                if (mm.mustHappenBeforeInstr(a.instr, b.instr) || mm.mustHappenBeforeInstr(b.instr, a.instr)) {
                    seen.insert({x, y});
                    continue;
                }

                RaceCandidate candidate{x, y, obj};
                candidate.accA = a.instr <= b.instr ? idx[i] : idx[j];
                candidate.accB = a.instr <= b.instr ? idx[j] : idx[i];
                llvm::errs() << "new candidate\n";
                llvm::errs() << "\tx = " << *p.getInstructions()[x] << "\n";
                llvm::errs() << "\ty = " << *p.getInstructions()[y] << "\n";

                seen.insert({x, y});
                out.push_back(candidate);
            }
        }
    }

    return out;
}
