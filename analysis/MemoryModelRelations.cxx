#include "MemoryModelRelations.h"
#include "analysis/AtomicUtil.h"
#include "analysis/SyncModel.h"
#include "llvm/ADT/STLExtras.h"
#include "llvm/ADT/SmallVector.h"
#include "andersen/PointsToAnalysis.h"
#include "util/Debug.h"

#include <algorithm>
#include <initializer_list>

MayRelations::MayRelations(const ProgramAnalysis &P, const PointsToAnalysis &PTA, const ThreadResolver &TR,
    const MemoryModel &MM, const std::vector<SyncEvent> &events, const Accesses &access):
    _p(P),
    _pta(PTA),
    _tr(TR),
    _mm(MM),
    _events(events),
    _accesses(access)
    {}

void MayRelations::run() {
    buildSW();
    buildRF();
    buildMO();

    auto countRel = [&](MayRelation r) {
        int c = 0;
        for (const MayEdge &e : _edges)
            if (e.rel == r)
                c++;
        return c;
    };

    INFO("MAY_SW: {}", countRel(MayRelation::MAY_SW));
    INFO("MAY_RF: {}", countRel(MayRelation::MAY_RF));
    INFO("MAY_MO: {}", countRel(MayRelation::MAY_MO));
    INFO("MUST_MO: {}", countRel(MayRelation::MUST_MO));
}

/*
 * Pairs a release event and acquire-event on a common object in two threads.
 *     Unlock -> Lock
*/
void MayRelations::buildSW() {
    // First, actual primitives..
    auto pairs = [&](SyncKind from, std::initializer_list<SyncKind> to) {
        for (const SyncEvent &x : _events) {
            if (x.kind != from)
                continue;

            for (const SyncEvent &y : _events) {
                if (!llvm::is_contained(to, y.kind) || !x.locations.intersects(y.locations))
                    continue;

                if (isCrossThread(x.instr, y.instr))
                    _edges.push_back({x.instr, y.instr, MayRelation::MAY_SW});
            }
        }
    };

    pairs(SyncKind::UNLOCK, {SyncKind::LOCK, SyncKind::RDLOCK, SyncKind::TRYLOCK});
    pairs(SyncKind::COND_SIGNAL, {SyncKind::COND_WAIT});
    pairs(SyncKind::SEM_POST, {SyncKind::SEM_WAIT});
    pairs(SyncKind::BARRIER_WAIT, {SyncKind::BARRIER_WAIT});

    // oncecalls have a routine that may-sw with every other once call on the same flag.
    for (const SyncEvent &o : _events) {
        if (o.kind != SyncKind::ONCE)
            continue;
        for (const SyncEvent &x : _events) {
            if (x.kind == SyncKind::ONCE && x.locations.intersects(o.locations) && isCrossThread(o.instr, x.instr))
                _edges.push_back({o.instr, x.instr, MayRelation::MAY_SW});
        }
    }

    // Second, actual atomics.
    for (const Access &w : _accesses.all()) {
        if (!w.atomic || !w.isWrite)
            continue;

        if (!AtomicUtil::isRelease(AtomicUtil::getOrderings(_p.getInstructions()[w.instr]).first))
            continue;

        for (const Access &r : _accesses.all()) {
            if (!r.atomic || !r.isRead || !checkBytes(w, r))
                continue;

            if (!AtomicUtil::isAcquire(AtomicUtil::getOrderings(_p.getInstructions()[r.instr]).first))
                continue;

            if (isCrossThread(w.instr, r.instr))
                _edges.push_back({w.instr, r.instr, MayRelation::MAY_SW});
        }
    }
}

/*
 * Atomic read may read from a write to a common location..
 * ..unless the read must HB the write.
*/
void MayRelations::buildRF() {
    for (const Access &r : _accesses.all()) {
        if (!r.atomic || !r.isRead)
            continue;

        for (const Access &w : _accesses.all()) {
            if (!w.isWrite || !checkBytes(w, r))
                continue;
            if (w.instr == r.instr && !isCrossThread(w.instr, r.instr))
                continue;
            if (_mm.mustHappenBeforeInstr(r.instr, w.instr))
                continue;
            _edges.push_back({w.instr, r.instr, MayRelation::MAY_RF});
        }
    }
}

/*
 * Builds MUST_MO and MAY_MO. MUST_MO when a write to one atomic location
 * must happen before the other, MAY_MO when neither must.
*/
void MayRelations::buildMO() {
    for (const auto &[obj, ids] : _accesses.getByObject()) {
        llvm::SmallVector<const Access*, 8> writes;
        bool atomicLoc = false;

        for (uint32_t k :ids) {
            const Access &a = _accesses.all()[k];
            atomicLoc |= a.atomic;
            if (a.isWrite) {
                writes.push_back(&a);
            }
        }

        if (!atomicLoc)
            continue;

        for (size_t i=0; i < writes.size(); i++) {
            for (size_t j=i; j < writes.size(); j++) {
                const Access &a = *writes[i];
                const Access &b = *writes[j];

                if (!checkBytes(a, b))
                    continue;

                if (i == j) {
                    if (isCrossThread(a.instr, b.instr))
                        _edges.push_back({a.instr, a.instr, MayRelation::MAY_MO});
                    continue;
                }

                if (_mm.mustHappenBeforeInstr(a.instr, b.instr))
                    _edges.push_back({a.instr, b.instr, MayRelation::MUST_MO});
                else if (_mm.mustHappenBeforeInstr(b.instr, a.instr))
                    _edges.push_back({b.instr, a.instr, MayRelation::MUST_MO});
                else
                    _edges.push_back({
                        std::min(a.instr, b.instr),
                        std::max(a.instr, b.instr),
                        MayRelation::MAY_MO
                    });
            }
        }
    }
}

bool MayRelations::isCrossThread(uint32_t x, uint32_t y) const {
    for (uint32_t tx : _tr.getThreadsExecuting(x)) {
        for (uint32_t ty : _tr.getThreadsExecuting(y)) {
            if (tx != ty || _tr.getAllThreads()[tx].m == Count::W)
                return true;
        }
    }
    return false;
}

bool MayRelations::reachesIn(uint32_t from, uint32_t to) const {
    return false;
}

/*
 * Returns T if its possible that a and b touch a common byte.
*/
bool MayRelations::checkBytes(const Access &a, const Access &b) {
    for (uint32_t la : a.locations) {
        for (uint32_t lb : b.locations) {
            const PtsLoc &x = _pta.locs[la];
            const PtsLoc &y = _pta.locs[lb];

            if (x.objectId == y.objectId &&
                x.offset < y.offset + b.size &&
                y.offset < x.offset + a.size)
                return true;
        }
    }
    return false;
}