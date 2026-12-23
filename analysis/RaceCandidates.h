#pragma once

#include "analysis/Lockset.h"
#include "analysis/MemoryModel.h"
#include "analysis/MHParallel.h"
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
};

inline bool overlaps(const PointsToAnalysis &pta, const Access &a, const Access &b, uint32_t objId) {
    const PtsObj &obj = pta.objs[objId];

    if (obj.kind == ObjectKind::UNIVERSAL)
        return true;

    for (uint32_t locA : a.locations) {
        if (pta.locs[locA].objectId != objId)
            continue;

        for (uint32_t locB : b.locations) {
            if (pta.locs[locB].objectId != objId)
                continue;

            uint64_t x = pta.locs[locA].offset;
            uint64_t y = pta.locs[locB].offset;

            if (x < y + b.size && y < x + a.size)
                return true;
        }
    }

    return false;
}

inline std::vector<RaceCandidate> findRaces(const ProgramAnalysis &p, const PointsToAnalysis &pta, const Accesses &acc, const MemoryModel &mm, const MHParallel &mhp, const llvm::BitVector &shared) {
    std::vector<RaceCandidate> out;
    llvm::DenseSet<std::pair<uint32_t, uint32_t>> seen;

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

                uint32_t x = std::min(a.instr, b.instr);
                uint32_t y = std::max(a.instr, b.instr);

                if (seen.contains({x, y}))
                    continue;

                if (!mhp.mhp(a.instr, b.instr)) {
                    DEBUG("not mhp\n");
                    continue;
                }

                // check if two lock sets exclude each other when some lock is held by both
                // AND at least one lock holds it exclusively.
                if (excludes(a.heldBefore, b.heldBefore)) {
                    seen.insert({x, y});
                    WARN("COMMON LOCK\n");
                    continue;
                }

                if (mm.mustHappenBeforeInstr(a.instr, b.instr) || mm.mustHappenBeforeInstr(b.instr, a.instr)) {
                    seen.insert({x, y});
                    continue;
                }

                RaceCandidate candidate{x, y, obj};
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
