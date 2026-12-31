#include "MHParallel.h"
#include "analysis/SyncModel.h"
#include "analysis/MemoryModel.h"
#include "analysis/ThreadResolver.h"
#include "util/Debug.h"
#include "llvm/ADT/SparseBitVector.h"
#include <stdint.h>

MHParallel::MHParallel(const ProgramAnalysis &P, const PointsToAnalysis &PTA, ThreadResolver &TR,
    const std::vector<SyncEvent> &events) :
    _p(P),
    _pta(PTA),
    _tr(TR),
    _events(events),
    _reach(TR.getAllThreads().size()),
    _regions(TR.getAllThreads().size())
{}

void MHParallel::run() {
    for (const Thread &t : _tr.getAllThreads()) {
        if (t.site == ~0u)
            continue;

        const Thread &parent = _tr.getAllThreads()[t.parent];
        _reach[t.id] = bfs(_p, _tr, parent, t.site, nullptr);

        if (t.fullJoin) {
            llvm::SparseBitVector<> joinSites;

            for (const SyncEvent &e : _events) {
                if (e.kind == SyncKind::JOIN && mayJoin(e, t) && _tr.isFullJoin(t, e.instr))
                    joinSites.set(e.instr);
            }

            _regions[t.id] = bfs(_p, _tr, parent, t.site, &joinSites);
            _regions[t.id].intersectWithComplement(joinSites);
        }

        // joined aggregate ends at the thread's region at loop exit
        if (t.aggregateJoined) {
            llvm::SparseBitVector<> barrier;
            for (uint32_t b : t.joinBarrier)
                barrier.set(b);
            llvm::SparseBitVector<> r = bfs(_p, _tr, parent, t.site, &barrier);
            r.intersectWithComplement(barrier);
            _regions[t.id] = r;
        }

        _regions[t.id].reset(t.site);
        _reach[t.id].reset(t.site);
    }
}

bool MHParallel::mhpThreads(uint32_t ta, uint32_t a, uint32_t tb, uint32_t b) const {
    const auto threads = _tr.getAllThreads();
    if (ta == tb)
        return threads[ta].m == Count::W;

    if (_tr.isAncestor(ta, tb)) {
        uint32_t child = getChildOnPath(ta, tb);
        return child == ~0u || overlapsChild(a, child);
    }

    if (_tr.isAncestor(tb, ta)) {
        uint32_t child = getChildOnPath(tb, ta);
        return child == ~0u || overlapsChild(b, child);
    }

    // could also be siblings maybe...
    if (threads[ta].parent == threads[tb].parent) {
        return !hasJoinedBeforeSpawn(ta, tb) && !hasJoinedBeforeSpawn(tb, ta);
    }

    return true;
}

bool MHParallel::mhp(uint32_t a, uint32_t b) const {
    uint32_t flag = _tr.getOnceFlag(a, _events);
    if (flag != ~0u && flag == _tr.getOnceFlag(b, _events))
        return false;

    for (uint32_t ta : _tr.getThreadsExecuting(a)) {
        for (uint32_t tb : _tr.getThreadsExecuting(b)) {
            if (mhpThreads(ta, a, tb, b)) {
                INFO("mhp (T) on:");
                INFO("\t[thread={}] {}", ta, *_p.getInstructions()[a]);
                INFO("\t[thread={}] {}", tb, *_p.getInstructions()[b]);
                return true;
            }
        }
    }
    return false;
}

uint32_t MHParallel::getChildOnPath(uint32_t a, uint32_t b) const {
    const auto &threads = _tr.getAllThreads();
    uint32_t x = b;

    while (threads[x].parent != a) {
        if (!threads[x].isJoined())
            return ~0u;
        x = threads[x].parent;
    }
    return x;
}

bool MHParallel::overlapsChild(uint32_t instrId, uint32_t child) const {
    return _tr.getAllThreads()[child].isJoined() ?
        _regions[child].test(instrId) : _reach[child].test(instrId);
}

bool MHParallel::hasJoinedBeforeSpawn(uint32_t a, uint32_t b) const {
    auto [it, fresh] = _joinedBeforeSpawn.try_emplace({a, b}, false);
    if (fresh)
        it->second = joinedBeforeSpawn(a, b);
    return it->second;
}

bool MHParallel::joinedBeforeSpawn(uint32_t a, uint32_t b) const {
    const Thread &ta = _tr.getAllThreads()[a];
    const Thread &tb = _tr.getAllThreads()[b];
    if (!ta.isJoined())
        return false;

    // agg join's loop exit dominates the siblings spawn
    if (ta.aggregateJoined) {
        for (uint32_t b : ta.joinBarrier) {
            uint32_t f = _p.getFunctionByInstrId(b);
            if (f == _p.getFunctionByInstrId(tb.site) && (b == tb.site ||
                _p.getDomTree(f).dominates(_p.getInstructions()[b], _p.getInstructions()[tb.site])))
                return true;
        }
    }

    for (const SyncEvent &e : _events) {
        if (e.kind != SyncKind::JOIN || !mayJoin(e, ta))
            continue;

        uint32_t f = _p.getFunctionByInstrId(e.instr);
        if (_tr.isFullJoin(ta, e.instr) && f == _p.getFunctionByInstrId(tb.site) &&
            _p.getDomTree(f).dominates(_p.getInstructions()[e.instr], _p.getInstructions()[tb.site])) {
            return true;
        }
    }

    return false;
}
