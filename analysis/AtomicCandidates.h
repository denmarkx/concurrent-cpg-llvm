// TODO: this should probably be a class

#pragma once
#include "analysis/Lockset.h"
#include "analysis/MemoryModel.h"
#include "analysis/SyncModel.h"
#include "andersen/PointsToAnalysis.h"
#include "program/ProgramAnalysis.h"
#include "llvm/ADT/SmallPtrSet.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/ADT/SparseBitVector.h"
#include "llvm/IR/InstrTypes.h"

#include <cstdint>
#include <deque>
#include <vector>

struct AtomicCandidate { 
    uint32_t first;
    uint32_t second;
    uint32_t other;
};

struct Region {
    uint32_t first;
    uint32_t second;
    uint32_t location;
    bool firstIsWrite;
    bool secondIsWrite;
};

inline bool noSyncBetween(const ProgramAnalysis &p, const std::vector<SyncEvent>& events, uint32_t a, uint32_t b) {
    llvm::SparseBitVector<> seen;
    std::deque<uint32_t> q;

    p.forEachSuccessor(a, [&](uint32_t n) {
        q.push_back(n);
    });

    while (!q.empty()) {
        uint32_t i = q.front();
        q.pop_front();

        if (i == b)
            return true;

        if (!seen.test_and_set(i))
            continue;

        if (llvm::isa<llvm::CallBase>(p.getInstructions()[i]) || !getEventsAt(events, i).empty())
            continue;

        p.forEachSuccessor(i, [&](uint32_t n) {
            q.push_back(n);
        });
    }
    return false;
}

inline bool dependsOn(const ProgramAnalysis &p, uint32_t second, uint32_t first) {
    const llvm::Instruction *r = p.getInstructions()[first];
    const llvm::Instruction *s = p.getInstructions()[second];
    uint32_t f = p.getFunctionByInstrId(first);

    llvm::SmallVector<std::pair<const llvm::Value*, unsigned int>, 8> work;
    work.push_back({r, 0});

    llvm::SmallPtrSet<const llvm::Value*, 16> seen;
    while (!work.empty()) {
        auto [v, d] = work.pop_back_val();

        if (!seen.insert(v).second)
            continue;

        for (const llvm::User *user : v->users()) {
            if (auto *store = llvm::dyn_cast<llvm::StoreInst>(user); store == s && store->getValueOperand() == v)
                return true;

            if (auto *branch = llvm::dyn_cast<llvm::BranchInst>(user)) {
                if (p.getDomTree(f).dominates(branch->getParent(), s->getParent()) && branch->getParent() != s->getParent())
                    return true;
            }

            if (d < 4 && llvm::isa<Instruction>(user) && !llvm::isa<llvm::StoreInst>(user))
                work.push_back({user, d+1});
        }
    }

    return false;
}

inline std::vector<Region> getRegions(const ProgramAnalysis &p, const Accesses &acc, const std::vector<SyncEvent>& events) {
    std::vector<Region> out;

    for (const auto &[obj, idx] : acc.getByObject()) {
        for (uint32_t i : idx) {
            for (uint32_t j : idx) {
                const Access &a = acc[i];
                const Access &b = acc[j];
                llvm::errs() << "checking pair:\n";
                llvm::errs() << "\t" << *p.getInstructions()[a.instr] << "\n";
                llvm::errs() << "\t" << *p.getInstructions()[b.instr] << "\n";

                if (a.instr == b.instr || !a.isRead) {
                    llvm::errs() << "\t\t cont on 1\n";
                    continue;
                }
                if (a.locations.count() != 1 || a.locations != b.locations) {
                    llvm::errs() << "\t\t cont on 2";
                    continue;
                }
                if (p.getFunctionByInstrId(a.instr) != p.getFunctionByInstrId(b.instr))
                    continue;
                if (!noSyncBetween(p, events, a.instr, b.instr) || !dependsOn(p, b.instr, a.instr))
                    continue;
                out.push_back({a.instr, b.instr, static_cast<uint32_t>(a.locations.find_first()), a.isWrite, b.isWrite});
            }
        }
    }

    return out;
}

inline bool isOrdered(const MemoryModel &mm, uint32_t a, uint32_t b) {
    return mm.mustHappenBeforeInstr(a, b) || mm.mustHappenBeforeInstr(b, a);
}

inline bool valid(bool w1, bool wx, bool w2) {
    if (!w1 && wx && !w2) return 1; // rwr
    if (w1 && wx && !w2) return 1; // wwr
    if (!w1 && wx && w2) return 1; // rww
    if (w1 && !wx && w2) return 1; // wrw
    return 0;
}

inline std::vector<AtomicCandidate> findViolations(const ProgramAnalysis &p, const PointsToAnalysis &pta, 
    const Accesses &acc, const MemoryModel &mm, const std::vector<SyncEvent>& events) { 

    std::vector<AtomicCandidate> out;

    llvm::errs() << "num regions = " << getRegions(p, acc, events).size() << "\n";

    for (const Region &r : getRegions(p, acc, events)) {
        const Access *first = nullptr;
        const Access *second = nullptr;

        for (const Access &x : acc.all()) {
            if (x.instr == r.first)
                first = &x;
            if (x.instr == r.second)
                second = &x;
        }

        llvm::errs() << "from current region:";
        llvm::errs() << "\t" << *p.getInstructions()[first->instr] << "\n";
        llvm::errs() << "\t" << *p.getInstructions()[second->instr] << "\n";

        for (const Access &x : acc.all()) {
            if (!x.locations.test(r.location))
                continue;

            if (isOrdered(mm, x.instr, r.first) || isOrdered(mm, x.instr, r.second))
                continue;

            llvm::SparseBitVector<> common = x.heldBefore;
            common &= first->heldBefore;
            common &= second->heldBefore;

            if (!common.empty())
                continue;

            if (valid(r.firstIsWrite, x.isWrite, r.secondIsWrite)) {
                llvm::errs() << "-- new atomic candidate --\n";
                llvm::errs() << "\t" << *p.getInstructions()[r.first] << "\n";
                llvm::errs() << "\t" << *p.getInstructions()[r.second] << "\n";
                out.push_back({r.first, r.second, x.instr});
            }
        }
    }

    return out;
}