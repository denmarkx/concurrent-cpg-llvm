#pragma once

#include "analysis/Lockset.h"
#include "analysis/MemoryModel.h"
#include "analysis/MHParallel.h"
#include "andersen/PointsToAnalysis.h"
#include "program/ProgramAnalysis.h"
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

inline std::vector<RaceCandidate> findRaces(const ProgramAnalysis &p, const PointsToAnalysis &pta, const Accesses &acc, const MemoryModel &mm, const MHParallel &mhp) {
    std::vector<RaceCandidate> out;
    llvm::DenseSet<std::pair<uint32_t, uint32_t>> seen;

    for (const auto &[obj, idx] : acc.getByObject()) {
        for (size_t i=0; i < idx.size(); i++) {
            for (size_t j=i; j < idx.size(); j++) {
                const Access &a = acc[idx[i]];
                const Access &b = acc[idx[j]];

                llvm::errs() << "a instr = " << a.instr << "\n";
                llvm::errs() << "b instr = " << b.instr << "\n";

                llvm::errs() << "a = " << *p.getInstructions()[a.instr] << "\n";
                llvm::errs() << "b = " << *p.getInstructions()[b.instr] << "\n";

                // Per C11/RC11, two atomics cannot be in a data race.
                if (a.atomic && b.atomic)
                    continue;

                if (!a.isWrite && !b.isWrite)
                    continue;

                if (!overlaps(pta, a, b, obj))
                    continue;

                uint32_t x = std::min(a.instr, b.instr);
                uint32_t y = std::max(a.instr, b.instr);

                if (seen.contains({x, y}))
                    continue;

                if (!mhp.mhp(a.instr, b.instr)) {
                    llvm::errs() << "!mhp\n";
                    continue;
                }

                if (a.heldBefore.intersects(b.heldBefore)) {
                    llvm::errs() << "lock guard\n";
                    seen.insert({x, y});
                    continue;
                }

                if (mm.mustHappenBeforeInstr(a.instr, b.instr) || mm.mustHappenBeforeInstr(b.instr, a.instr)) {
                    llvm::errs() << "RaceCandidate: mustHappenBeforeInstr\n";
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
