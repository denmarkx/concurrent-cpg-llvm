#include "SyncModel.h"
#include "analysis/ThreadResolver.h"
#include "andersen/PointsToAnalysis.h"
#include "program/OperationSummary.h"
#include "util/Debug.h"
#include "llvm/ADT/STLExtras.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/ADT/SparseBitVector.h"
#include "llvm/IR/InstrTypes.h"

static llvm::SparseBitVector<> resolveArg(const PointsToAnalysis &pta, const llvm::CallBase &cb, ArgRef r) {
    if (r.index >= cb.arg_size())
        return {};

    const llvm::SparseBitVector<> &p = pta.ptsOf(cb.getArgOperand(r.index));
    if (!r.deref)
        return p;

    llvm::SparseBitVector<> out;
    for (uint32_t l : p) {
        uint32_t f = pta.findLoc(pta.locs[l].objectId, pta.locs[l].offset + *r.deref);
        if (f != ~0u)
            out |= pta.contentsOf(f);
    }
    return out;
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

    if (auto *load = llvm::dyn_cast<llvm::LoadInst>(
        cb.getArgOperand(p[Role::HANDLE_IN]->index)->stripPointerCasts())) {
        return pta.ptsOf(load->getPointerOperand());
    }

    return {};
}

std::vector<SyncEvent> buildSyncEvents(const ProgramAnalysis &p, const PointsToAnalysis &pta, const OperationIndex &s) {
    std::vector<SyncEvent> out;

    for (uint32_t i=0; i < p.getInstructions().size(); i++) {
        const llvm::CallBase *cb = llvm::dyn_cast<llvm::CallBase>(p.getInstructions()[i]);
        if (!cb) continue;

        const Operation *o = s.lookup(*cb->getFunction());
        if (o && o->fromWrapper) continue;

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

                SyncEvent e2{i, SyncKind::COND_WAIT, p, mutex};
                e2.step = 1;

                SyncEvent e3{i, SyncKind::LOCK, p, mutex};
                e3.step = 2;

                for (SyncEvent *e : {&e1, &e2, &e3}) {
                    e->hasSingleCallee = operations.size() == 1;
                    out.push_back(std::move(*e));
                }
                continue;
            }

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
