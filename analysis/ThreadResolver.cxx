#include "analysis/ThreadResolver.h"
#include "analysis/SyncModel.h"
#include "andersen/PointsToAnalysis.h"
#include "llvm/ADT/BitVector.h"
#include "llvm/ADT/SmallVector.h"
#include <deque>

ThreadResolver::ThreadResolver(const ProgramAnalysis &P, PointsToAnalysis &PTA, const OperationIndex &S, std::vector<SyncEvent> &syncEvents) :
    _p(P), _pta(PTA), _s(S), _syncEvents(syncEvents) {}

void ThreadResolver::run() {
    buildCallGraph();
    discover();
}

void ThreadResolver::buildCallGraph() {
    _callGraph = CallGraph(_p.getFunctions().size());

    for (const auto &[site, targets] : _pta.callTgts) {
        llvm::errs() << "tgt\n";
        for (const llvm::Function *f : targets) {
            llvm::errs() << "bcg: f = " << f->getName() << "\n";
            if (f->isDeclaration()) 
                continue;

            llvm::errs() << "addedge\n";
            _callGraph.addEdge(_p.getFunctionByInstrId(site), _p.getFuncId(f), site, _s.lookup(*f) != nullptr);
        }
    }

    _callGraph.finish();
}

void ThreadResolver::discover() {
    // TODO: main thread
    Thread main{};
    const llvm::Function *f = _p.m->getFunction("main");
    main.entries.push_back(_p.getFuncId(f));
    main.m = Count::One;
    llvm::errs() << "main entries = " << _p.getFuncId(f) << "\n";
    main.exec.assign(_p.getFunctions().size(), Count::Zero);
    _threads.push_back(main);

    std::deque<uint32_t> work{0};

    while (!work.empty()) {
        uint32_t tId = work.front();
        work.pop_front();

        llvm::errs() << "current tid: " << tId << "\n";
        llvm::errs() << "_threads[tId].entries size = " << _threads[tId].entries.size() << "\n";
        llvm::BitVector runs = _callGraph.closure(_threads[tId].entries);
        llvm::errs() << "after runs\n";
        for (uint32_t k=0; k < _pta.spawns.size(); k++) {
            const SpawnInfo &sp = _pta.spawns[k];
            llvm::errs() << sp.site << "\n";
            if (!runs.test(_p.getFunctionByInstrId(sp.site)))
                continue;

            for (uint32_t r : routines(sp)) {
                // if a (site, routine) already exists on the path to main, we fold it into its ancestor.
                if (uint32_t a = getAncestor(tId, sp.site, r); ~a != 0u) {
                    _threads[a].recursive = true;
                    continue;
                }

                auto [it, fresh] = _byKey.try_emplace(ThreadKey{sp.site, r, tId});
                if (!fresh)
                    continue;

                uint32_t newId = _threads.size();
                it->second = newId;

                _threads.push_back(makeChild(tId, sp.site, r, k));
                _childrenAt[sp.site].push_back(newId);
                work.push_back(newId);
            }
        }
    }

    auto cplus = [&](Count a, Count b){
        if (a == Count::Zero)
            return b;
        if (b == Count::Zero)
            return a;
        return Count::W;
    };

    auto cx = [&](Count a, Count b){
        if (a == Count::Zero || b == Count::Zero)
            return Count::Zero;

        return (a == Count::One && b == Count::One) ?
            Count::One : Count::W;
    };

    auto countIfCycle = [&](uint32_t i) {
        return _p.getBlock(_p.getBlockFromInstr(i)).inCycle ? Count::W : Count::One;
    };

    bool changed = 1;
    while (changed) {
        changed = 0;

        for (Thread &t : _threads) {
            std::vector<Count> next(_p.getFunctions().size(), Count::Zero);

            for (uint32_t e : t.entries) {
                next[e] = cplus(next[e], t.m);
            }

            for (const std::vector<uint32_t> &scc : _callGraph.sccsCallersFirst()) {
                Count in = Count::Zero;
                for (uint32_t f : scc) {
                    in = cplus(in, next[f]);
                    llvm::errs() << in << "\n";
                }

                if (in == Count::Zero)
                    continue; // never reached by t

                if (_callGraph.isRecursive(scc[0]))
                    for (uint32_t f : scc)
                        next[f] = Count::W;

                for (uint32_t f : scc) {
                    for (const CallEdge &e : _callGraph.edgesFrom(f)) {
                        if (e.viaPrimitive)
                            continue;

                        if (_callGraph.sccOf(e.callee) == _callGraph.sccOf(f))
                            continue;

                        next[e.callee] = cplus(next[e.callee], cx(next[f], countIfCycle(e.site)));
                    }
                }
            }

            if (next != t.exec) {
                t.exec = std::move(next);
                llvm::errs() << "c=1\n";
                changed = 1;
            }
        }

        for (Thread &t : _threads) {
            if (t.site == ~0u)
                continue;

            Count pntL = cx(_threads[t.parent].exec[_p.getFunctionByInstrId(t.site)],
                countIfCycle(t.site));
            Count m = pntL == Count::One && !t.recursive ? Count::One : Count::W;

            if (m != t.m) {
                t.m = m;
                changed = 1;
            }
        }
    }

    // A lock can be in the must set iff the analiss knows which mutex it is.
    // ..thus, we need to somehow identify stack/heap objs as these "singletons"
    // otherwise, we cannot assume that its allocation site runs at most once.
    // which yields something unsound (probably)
    for (PtsObj &obj : _pta.objs) {
        // globals belong in the global scope (obviously)
        // and functions are also technically apart of "global" scope in LLVM
        if (obj.kind == ObjectKind::GLOBAL || obj.kind == ObjectKind::FUNC) {
            obj.singleton = true;
            continue;
        }

        auto *site = llvm::dyn_cast<llvm::Instruction>(obj.site);
        uint32_t id = site ? _p.getInstrId(site) : ~0u;
        if (id == ~0u) {
            obj.singleton = false;
            continue;
        }

        Count total = Count::Zero;
        for (const Thread &t : _threads) {
            total = cx(total, cx(t.exec[_p.getFunctionByInstrId(id)], countIfCycle(id)));
        }
        obj.singleton = total == Count::One;
    }

    // for sync events, its important to denote if its over-approx'd or not.
    for (SyncEvent &e : _syncEvents) {
        if (e.locations.count() != 1)
            continue;

        uint32_t loc = e.locations.find_first();
        const PtsObj &obj = _pta.objs[_pta.locs[loc].objectId];
        if (obj.singleton) {
            e.strong = true;
            e.lockLocation = loc;
        }
    }

}

llvm::SmallVector<uint32_t, 2> ThreadResolver::routines(const SpawnInfo &sp) {
    llvm::SmallVector<uint32_t, 2> out;
    for (const llvm::Function *f : sp.routines)
        if (!f->isDeclaration())
            out.push_back(_p.getFuncId(f));

        if (!out.empty())
            return out;

        for (const llvm::Function *f : _pta.escaped)
            if (!f->isDeclaration() && f->arg_size() <= 1)
                out.push_back(_p.getFuncId(f));
      return out;
}

Thread ThreadResolver::makeChild(uint32_t parent, uint32_t site, uint32_t routine, uint32_t k) {
    llvm::errs() << "new thread!!!! pnt = " << parent << "\n site = " << site << "\n routine = " << routine << "\n\n";
    Thread t{
        uint32_t(_threads.size()), 
        site,
        parent,
        Count::One,
        false,
        {},
        {routine}
    };

    t.exec.assign(_p.getFunctions().size(), Count::Zero);

    for (const SyncEvent &e : getEventsAt(_syncEvents, site)) {
        if (e.kind == SyncKind::SPAWN) {
            llvm::errs() << "\tsetting handlelocs.\n";
            t.handleLocs |= e.locations;
        }
    }
    return t;
}

llvm::SmallVector<uint32_t, 2> ThreadResolver::getThreadsExecuting(uint32_t instrId) const {
    llvm::SmallVector<uint32_t, 2> retval;

    for (const Thread &t : _threads) {
        if (t.exec[_p.getFunctionByInstrId(instrId)] != Count::Zero)
            retval.push_back(t.id);
    }

    return retval;
}

llvm::ArrayRef<Thread> ThreadResolver::getAllThreads() const {
    return _threads;
}

const CallGraph& ThreadResolver::getCallGraph() const {
    return _callGraph;
}

llvm::ArrayRef<uint32_t> ThreadResolver::getSpawnedAt(uint32_t site) const {
    auto it = _childrenAt.find(site);
    if (it == _childrenAt.end()) return {};
    return it->second;
}

llvm::SmallVector<uint32_t, 2> ThreadResolver::getJoinedAt(uint32_t join) const {
    llvm::SmallVector<uint32_t, 2> out;
    for (const SyncEvent &e : getEventsAt(_syncEvents, join)) {
        if (e.kind == SyncKind::JOIN) {
            for (const Thread &t : _threads) {
                if (t.site != ~0u && mayJoin(e, t))
                    out.push_back(t.id);
            }
        }
    }
    return out;
}

/*
 * Nearest thread on path t, parent(t), ..., main at (site, routine)
*/
uint32_t ThreadResolver::getAncestor(uint32_t t, uint32_t site, uint32_t routine) const {
    for (uint32_t a = t; a != ~0u; a = _threads[a].parent) {
        if (_threads[a].site == site && _threads[a].entries[0] == routine)
            return a;
    }
    return ~0u;
}
