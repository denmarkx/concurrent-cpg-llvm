// TODO: this should probably be a class

#pragma once
#include "analysis/Lockset.h"
#include "analysis/MemoryModel.h"
#include "analysis/SyncModel.h"
#include "analysis/MHParallel.h"
#include "andersen/PointsToAnalysis.h"
#include "program/ProgramAnalysis.h"
#include "llvm/ADT/BitVector.h"
#include "llvm/ADT/SmallPtrSet.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/ADT/SparseBitVector.h"
#include "llvm/IR/InstrTypes.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/IntrinsicInst.h"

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

/*
 * Determines whether a call to f may-sw.
*/
inline bool checkCallMaySync(const ProgramAnalysis &p, const std::vector<SyncEvent>& events,
    const llvm::Function *f, unsigned int depth, llvm::SmallPtrSetImpl<const llvm::Function*> &seen) {

    if (!f)
        return true;
    if (f->isIntrinsic() || f->doesNotAccessMemory())
        return false;
    if (f->isDeclaration() || depth == 0)
        return true;
    if (!seen.insert(f).second)
        return false;

    const FunctionInfo &fi = p.getFunctions()[p.getFuncId(f)];
    for (uint32_t i=fi.startInstr; i < fi.endInstr; i++) {
        if (!getEventsAt(events, i).empty())
            return true;
        if (auto *cb = llvm::dyn_cast<llvm::CallBase>(p.getInstructions()[i])) {
            if (!llvm::isa<llvm::IntrinsicInst>(cb) &&
                checkCallMaySync(p, events, cb->getCalledFunction(), depth-1, seen))
                return true;
        }
    }

    return false;
}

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

        if (!getEventsAt(events, i).empty())
            continue;

        const llvm::Instruction *instr = p.getInstructions()[i];
        if (auto *cb = llvm::dyn_cast<llvm::CallBase>(instr); cb && !llvm::isa<llvm::IntrinsicInst>(cb)) {
            llvm::SmallPtrSet<const llvm::Function*, 8> work;
            if (checkCallMaySync(p, events, cb->getCalledFunction(), 4, work))
                continue;
        }

        p.forEachSuccessor(i, [&](uint32_t n) {
            q.push_back(n);
        });
    }
    return false;
}

inline void forwardSlice(const llvm::Value *v, unsigned depth, llvm::SmallPtrSetImpl<const llvm::Value *> &out) {
    for (const llvm::User *user : v->users()) {
        if (llvm::isa<Instruction>(user) && !llvm::isa<llvm::StoreInst>(user) && out.insert(user).second && depth > 0)
            forwardSlice(user, depth-1, out);
    }
}

inline bool dependsOn(const ProgramAnalysis &p, uint32_t second, uint32_t first) {
    const llvm::Instruction *r = p.getInstructions()[first];
    const llvm::Instruction *s = p.getInstructions()[second];
    uint32_t f = p.getFunctionByInstrId(first);

    llvm::SmallPtrSet<const llvm::Value *, 16> work;
    forwardSlice(r, 4, work);

    if (auto *store = llvm::dyn_cast<llvm::StoreInst>(s)) {
        if (store->getValueOperand() == r || work.contains(store->getValueOperand()))
        return true;
    }

    for (const llvm::Value *user : work) {
        if (auto *branch = llvm::dyn_cast<llvm::BranchInst>(user)) {
            if (p.getDomTree(f).dominates(branch->getParent(), s->getParent()) && branch->getParent() != s->getParent())
                return true;
        }
    }

    // s can actually produce some value..perhaps a load or atomicrmw.
    if (!s->getType()->isVoidTy()) {
        llvm::SmallPtrSet<const llvm::Value *, 16> work2;
        forwardSlice(s, 4, work2);
        for (const llvm::Value *user : work2) {
            if (work.contains(user))
                return true;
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

                if (a.instr == b.instr || !a.isRead) {
                    continue;
                }
                if (a.locations.count() != 1 || a.locations != b.locations) {
                    continue;
                }
                if (p.getFunctionByInstrId(a.instr) != p.getFunctionByInstrId(b.instr))
                    continue;
                if (!noSyncBetween(p, events, a.instr, b.instr) || !dependsOn(p, b.instr, a.instr))
                    continue;

                auto *cxhg = llvm::dyn_cast<llvm::AtomicCmpXchgInst>(p.getInstructions()[b.instr]);
                if (cxhg && cxhg->getCompareOperand()->stripPointerCasts() == p.getInstructions()[a.instr])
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
    const Accesses &acc, const MemoryModel &mm, const std::vector<SyncEvent>& events, const MHParallel &mhp, const llvm::BitVector &shared) { 

    std::vector<AtomicCandidate> out;

    for (const Region &r : getRegions(p, acc, events)) {
        const Access *first = nullptr;
        const Access *second = nullptr;

        for (const Access &x : acc.all()) {
            if (x.instr == r.first)
                first = &x;
            if (x.instr == r.second)
                second = &x;
        }

        if (!shared.test(pta.locs[r.location].objectId))
            continue;

        for (const Access &x : acc.all()) {
            if (!x.locations.test(r.location))
                continue;

            if (!mhp.mhp(x.instr, r.first) || !mhp.mhp(x.instr, r.second))
                continue;

            if (isOrdered(mm, x.instr, r.first) || isOrdered(mm, x.instr, r.second))
                continue;
            
            llvm::SparseBitVector<> region = first->heldBefore;
            region &= second->heldBefore;
            if (excludes(region, x.heldBefore))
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