#pragma once
#include "analysis/Lockset.h"
#include "analysis/MemoryModel.h"
#include "analysis/Ownership.h"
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
    bool split = false;
    llvm::SparseBitVector<> released;
};

struct Region {
    uint32_t first;
    uint32_t second;
    uint32_t location;
    bool firstIsWrite;
    bool secondIsWrite;
    bool split = false;
    llvm::SparseBitVector<> released;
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

inline bool isOnlyLocksBetween(const ProgramAnalysis &p, const std::vector<SyncEvent>& events, 
    uint32_t a, uint32_t b, llvm::SparseBitVector<> &released) {

    // instructions on a path from a->b
    llvm::DenseMap<uint32_t, llvm::SmallVector<uint32_t, 2>> preds;
    llvm::SparseBitVector<> seen;
    std::deque<uint32_t> q;
    q.push_back(a);
    seen.set(a);
    while (!q.empty()) {
        uint32_t i = q.front();
        q.pop_front();
        if (i == b && i != a)
            continue;
        p.forEachSuccessor(i, [&](uint32_t n) {
            preds[n].push_back(i);
            if (!seen.test_and_set(n))
                return;
            q.push_back(n);
        });
    }

    if (!seen.test(b))
        return false;

    llvm::SparseBitVector<> between;
    q.push_back(b);
    while (!q.empty()) {
        uint32_t i = q.front();
        q.pop_front();
        for (uint32_t pr : preds.lookup(i))
            if (pr != a && between.test_and_set(pr))
                q.push_back(pr);
    }

    // check for the locks in betwene
    bool sawLock = false;
    for (uint32_t i : between) {
        for (const SyncEvent &e : getEventsAt(events, i)) {
            if (e.kind == SyncKind::UNLOCK) {
                for (uint32_t l : e.locations)
                    released.set(l & ~sharedBit);
                sawLock = true;
            } else if (e.kind == SyncKind::LOCK || e.kind == SyncKind::TRYLOCK || e.kind == SyncKind::RDLOCK) {
                sawLock = true;
            } else {
                return false;
            }
        }

        if (getEventsAt(events, i).empty())
            if (auto *cb = llvm::dyn_cast<llvm::CallBase>(p.getInstructions()[i]); cb && !llvm::isa<llvm::IntrinsicInst>(cb)) {
                llvm::SmallPtrSet<const llvm::Function*, 8> work;
                if (checkCallMaySync(p, events, cb->getCalledFunction(), 4, work))
                    return false;
            }
    }

    return sawLock && !released.empty();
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
                if (!dependsOn(p, b.instr, a.instr))
                    continue;

                llvm::SparseBitVector<> released;
                bool split = false;

                if (!noSyncBetween(p, events, a.instr, b.instr)) {
                    // only a stale val written back:
                    if (a.isWrite || !b.isWrite || !isOnlyLocksBetween(p, events, a.instr, b.instr, released))
                        continue;

                    bool check = llvm::any_of(idx, [&](uint32_t k) {
                        const Access &r2 = acc[k];
                        return r2.isRead && r2.instr != a.instr && r2.instr != b.instr &&
                               r2.locations == a.locations &&
                               p.getFunctionByInstrId(r2.instr) == p.getFunctionByInstrId(b.instr) &&
                               noSyncBetween(p, events, r2.instr, b.instr) && dependsOn(p, b.instr, r2.instr);
                    });
                    if (check)
                        continue;
                    split = true;
                }

                auto *cxhg = llvm::dyn_cast<llvm::AtomicCmpXchgInst>(p.getInstructions()[b.instr]);
                if (cxhg && cxhg->getCompareOperand()->stripPointerCasts() == p.getInstructions()[a.instr])
                    continue;

                Region r{a.instr, b.instr, static_cast<uint32_t>(a.locations.find_first()), a.isWrite, b.isWrite};
                r.split = split;
                r.released = released;
                out.push_back(r);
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
    const Accesses &acc, const MemoryModel &mm, const std::vector<SyncEvent>& events,
    const MHParallel &mhp, const llvm::BitVector &shared, const Ownership *ownership = nullptr) { 

    std::vector<AtomicCandidate> out;
    llvm::DenseMap<uint32_t, const Access*> at;
    llvm::DenseMap<uint32_t, const std::vector<uint32_t>*> byObject;

    for (const Access &x : acc.all())
        at[x.instr] = &x;

    for (const auto &[obj, idx] : acc.getByObject())
        byObject[obj] = &idx;

    for (const Region &r : getRegions(p, acc, events)) {
        const Access *first = at.lookup(r.first);
        const Access *second = at.lookup(r.second);

        uint32_t obj = pta.locs[r.location].objectId;
        if (!shared.test(obj) || !byObject.count(obj))
            continue;

        if (ownership && (ownership->isOwned(r.first) || ownership->isOwned(r.second)))
            continue;

        for (uint32_t k : *byObject[obj]) {
            const Access &x = acc[k];
            if (!x.locations.test(r.location))
                continue;

            if (!mhp.mhp(x.instr, r.first) || !mhp.mhp(x.instr, r.second))
                continue;

            if (ownership && ownership->isOwned(x.instr))
                continue;

            if (isOrdered(mm, x.instr, r.first) || isOrdered(mm, x.instr, r.second))
                continue;
            
            llvm::SparseBitVector<> region = first->heldBefore;
            region &= second->heldBefore;
            for (uint32_t l : r.released) {
                region.reset(l);
                region.reset(l | sharedBit);
            }

            if (excludes(region, x.heldBefore))
                continue;

            if (valid(r.firstIsWrite, x.isWrite, r.secondIsWrite)) {
                llvm::errs() << "-- new atomic candidate --\n";
                llvm::errs() << "\t" << *p.getInstructions()[r.first] << "\n";
                llvm::errs() << "\t" << *p.getInstructions()[r.second] << "\n";
                out.push_back({r.first, r.second, x.instr, r.split, r.released});
            }
        }
    }

    return out;
}