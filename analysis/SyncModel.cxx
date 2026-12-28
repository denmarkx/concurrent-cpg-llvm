#include "SyncModel.h"
#include "analysis/ThreadResolver.h"
#include "andersen/PointsToAnalysis.h"
#include "program/OperationSummary.h"
#include "util/Debug.h"
#include "llvm/ADT/STLExtras.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/ADT/SparseBitVector.h"
#include "llvm/IR/InstrTypes.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/IntrinsicInst.h"

static llvm::SparseBitVector<> resolveArg(const PointsToAnalysis &pta, const llvm::CallBase &cb, ArgRef r) {
    bool ret = r.index == ArgRef::kRet;
    if (!ret && r.index >= cb.arg_size())
        return {};

    const llvm::Value *v = ret ?
        static_cast<const llvm::Value*>(&cb) :
        cb.getArgOperand(r.index);

    const llvm::SparseBitVector<> &p = pta.ptsOf(v);
    if (!r.deref)
        return p;

    llvm::SparseBitVector<> out;
    llvm::DenseSet<uint32_t> done;
    for (uint32_t l : p) {
        uint32_t f = pta.findLoc(pta.locs[l].objectId, pta.locs[l].offset + *r.deref);
        if (f != ~0u && done.insert(pta.contentsKey(f)).second)
            out |= pta.contentsOf(f);
    }
    return out;
}

/*
 * Attempts to identify the stack slots whose only writer is 
 * a memcpy from 1 loc and is a copy of that location.
*/
static llvm::SparseBitVector<> handleRoots(const PointsToAnalysis &pta, llvm::SparseBitVector<> locs) {
    for (int depth=0; depth < 4 && locs.count() == 1; depth++) {
        const PtsObj  &o = pta.objs[pta.locs[locs.find_first()].objectId];

        auto *slot = llvm::dyn_cast_or_null<llvm::AllocaInst>(o.site);
        if (!slot)
            break;

        const llvm::MemCpyInst *single = nullptr;
        bool other = false;

        for (const llvm::User *user : slot->users()) {
            if (auto *mcpy = llvm::dyn_cast<llvm::MemCpyInst>(user); mcpy && mcpy->getRawDest() == slot) {
                other |= single != nullptr;
                single = mcpy;
            } else if (auto *store = llvm::dyn_cast<llvm::StoreInst>(user); store && store->getPointerOperand() == slot)
                other = true;
        }

        if (!single || other)
            break;

        llvm::SparseBitVector<> src = pta.ptsOf(single->getRawSource());
        if (src.count() != 1)
            break;
        locs = src;
    }
    return locs;
}

static llvm::SparseBitVector<> handleLocations(const PointsToAnalysis &pta, const SyncEvent &e, const llvm::CallBase &cb) {
    const Operation &p = *e.op;
    if (e.kind == SyncKind::SPAWN) {
        if (p[Role::HANDLE_OUT])
            return resolveArg(pta, cb, *p[Role::HANDLE_OUT]);
    }

    // Everything that follows is technically a join or anything that accepts some handle.
    if (!p[Role::HANDLE_IN] || p[Role::HANDLE_IN]->index >= cb.arg_size())
        return {};

    // the handle itself can be ptr-valued.
    const llvm::Value *arg = cb.getArgOperand(p[Role::HANDLE_IN]->index)->stripPointerCasts();
    if (arg->getType()->isPointerTy() && !pta.ptsOf(arg).empty())
        return handleRoots(pta, pta.ptsOf(arg));

    // POSIX-style thread handles
    if (auto *load = llvm::dyn_cast<llvm::LoadInst>(arg))
        return handleRoots(pta, pta.ptsOf(load->getPointerOperand()));

    return {};
}

std::vector<SyncEvent> buildSyncEvents(const ProgramAnalysis &p, const PointsToAnalysis &pta, const OperationIndex &s) {
    std::vector<SyncEvent> out;

    for (uint32_t i=0; i < p.getInstructions().size(); i++) {
        const llvm::CallBase *cb = llvm::dyn_cast<llvm::CallBase>(p.getInstructions()[i]);
        if (!cb) continue;

        if (s.lookup(*cb->getFunction()))
            continue;

        llvm::SmallVector<const Operation*, 2> operations;
        for (const llvm::Function *f : pta.callTgts.lookup(i)) {
            if (const Operation *p = s.lookup(*f))
                operations.push_back(p);
        }

        for (const Operation* p : operations) {
            // cond wait is 3 events: release, wait, reacquire
            if (p->event == Event::COND_WAIT) {
                llvm::SparseBitVector<> mutex = resolveArg(pta, *cb, *(*p)[Role::MUTEX]);
                llvm::SparseBitVector<> cond = resolveArg(pta, *cb, *(*p)[Role::OBJECT]);

                SyncEvent e1{i, SyncKind::UNLOCK, p, mutex};
                e1.step = 0;

                SyncEvent e2{i, SyncKind::COND_WAIT, p, cond};
                e2.step = 1;

                SyncEvent e3{i, SyncKind::LOCK, p, mutex};
                e3.step = 2;

                for (SyncEvent *e : {&e1, &e2, &e3}) {
                    e->hasSingleCallee = operations.size() == 1;
                    out.push_back(std::move(*e));
                }
                continue;
            }

            if (getSyncKind(p->event) == SyncKind::NO_SYNC)
                continue;

            SyncEvent e{i, getSyncKind(p->event), p};
            e.hasSingleCallee = operations.size() == 1;

            if (e.kind == SyncKind::SPAWN || e.kind == SyncKind::JOIN)
                e.locations = handleLocations(pta, e, *cb);
            else if (const std::optional<ArgRef> &r = (*p)[Role::OBJECT])
                e.locations = resolveArg(pta, *cb, *r);
            out.push_back(std::move(e));
        }
    }

    INFO("Total Sync Events: {}", out.size());
    return out;
}

llvm::ArrayRef<SyncEvent> getEventsAt(llvm::ArrayRef<SyncEvent> events, uint32_t i) {
    auto low = llvm::partition_point(events, [&](const SyncEvent &e) {
        return e.instr < i;
    });

    auto high = std::find_if(low, events.end(), [&](const SyncEvent &e) {
        return e.instr != i;
    });

    return llvm::ArrayRef<SyncEvent>(low, high);
}

bool mayJoin(const SyncEvent &join, const Thread &t) {
    return join.locations.intersects(t.handleLocs);
}
