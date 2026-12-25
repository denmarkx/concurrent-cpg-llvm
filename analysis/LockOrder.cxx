#include "analysis/LockOrder.h"
#include "llvm/ADT/DenseMap.h"
#include "llvm/IR/InstrTypes.h"
#include "llvm/IR/Instructions.h"

#include <functional>
#include <algorithm>
#include <set>

/*
 * Blocking lock on m while l may be held gets an edge.
 * non-waiting trylocks give no edges.
 * acquiring some lock that is already must-held (through a strong event!) is a self deadlock.
*/
void LockOrder::addEdges(const SyncEvent &e, uint32_t t, const llvm::SparseBitVector<> &may,
    const llvm::SparseBitVector<> &must, const llvm::SparseBitVector<> &mustAll,
    const llvm::SparseBitVector<> &released, const llvm::SparseBitVector<> &acquired, bool strong) {

    for (uint32_t held : may) {
        if (released.test(held))
            continue;

        for (uint32_t l : acquired) {
            if (held != l)
                _edges.push_back({held, l, e.instr, t, must});
            else if (strong && must.test(l) && !isRecursiveMutex(l))
                _self.push_back({e.instr, t, l});
            else if (strong && e.kind == SyncKind::LOCK && mustAll.test(l | sharedBit))
                _self.push_back({e.instr, t, l});
        }
    }
}

void LockOrder::collect() {
    for (const SyncEvent &e : _events) {
        // read locks wait for writers
        if (e.kind != SyncKind::LOCK && e.kind != SyncKind::RDLOCK)
            continue;
        if (!e.op)
            continue;

        if (expandAtCallSites(e))
            continue;

        const llvm::SparseBitVector<> &may = _locks.getMayAt(e.instr);
        const llvm::SparseBitVector<> &mustAll = _locks.getMustAt(e.instr);

        llvm::SparseBitVector<> must;
        for (uint32_t l : mustAll)
            if (!(l & sharedBit))
                must.set(l);

        llvm::SparseBitVector<> released;
        if (e.step == 2) {
            released = e.locations;
            must.intersectWithComplement(released);
        }

        for (uint32_t t : _tr.getThreadsExecuting(e.instr))
            addEdges(e, t, may, must, mustAll, released, e.locations, e.strong);
    }
}

int LockOrder::lockedParameter(const SyncEvent &e) const {
    // lock/unlock can name the mutex object
    // wrt to condwaits, the reacq. is usually what does it.
    const std::optional<ArgRef> &m = e.step == 2 && (*e.op)[Role::MUTEX] ?
        (*e.op)[Role::MUTEX] : (*e.op)[Role::OBJECT];

    auto *cb = llvm::dyn_cast<llvm::CallBase>(_p.getInstructions()[e.instr]);

    if (!m || !cb || m->deref || m->index >= cb->arg_size())
        return -1;

    auto *arg = llvm::dyn_cast<llvm::Argument>(cb->getArgOperand(m->index)->stripPointerCasts());
    return arg ? int(arg->getArgNo()) : -1;
}

/*
 * Helper that might locks params: f(p, q) { lock(p); lock(q); } 
*/
bool LockOrder::expandAtCallSites(const SyncEvent &e) {
    int param = lockedParameter(e);
    if (param < 0)
        return false;

    uint32_t f = _p.getFunctionByInstrId(e.instr);

    llvm::ArrayRef<CallEdge> in = _tr.getCallGraph().edgesInto(f);
    if (in.empty() || llvm::any_of(in, [](const CallEdge &c) { return c.viaPrimitive; }))
        return false;

    const llvm::DominatorTree &dt = _p.getDomTree(f);
    const llvm::Instruction *at = _p.getInstructions()[e.instr];

    llvm::SmallVector<int, 4> heldParams;
    for (const SyncEvent &o : _events) {
        if (&o == &e || (o.kind != SyncKind::LOCK && o.kind != SyncKind::RDLOCK) || !o.op)
            continue;

        if (_p.getFunctionByInstrId(o.instr) != f)
            continue;
        
        int q = lockedParameter(o);
        const llvm::Instruction *oi = _p.getInstructions()[o.instr];
        
        if (q < 0 || !dt.dominates(oi, at))
            continue;
        
        bool unlocked = false;
        for (const SyncEvent &u : _events) {
            if (u.kind != SyncKind::UNLOCK || !u.op || _p.getFunctionByInstrId(u.instr) != f)
                continue;
            const llvm::Instruction *ui = _p.getInstructions()[u.instr];
            if (lockedParameter(u) == q && dt.dominates(oi, ui) && dt.dominates(ui, at))
                unlocked = true;
        }
        
        if (!unlocked)
            heldParams.push_back(q);
    }

    for (const CallEdge &c : in) {
        auto *cs = llvm::dyn_cast<llvm::CallBase>(_p.getInstructions()[c.site]);
        if (!cs || unsigned(param) >= cs->arg_size())
            return false;
    }

    for (const CallEdge &c : in) {
        auto *cs = llvm::cast<llvm::CallBase>(_p.getInstructions()[c.site]);
        const llvm::SparseBitVector<> &acquired = _pta.ptsOf(cs->getArgOperand(param));
        llvm::SparseBitVector<> may = _locks.getMayAt(c.site);
        llvm::SparseBitVector<> mustAll = _locks.getMustAt(c.site);
        for (int q : heldParams) {
            if (unsigned(q) >= cs->arg_size())
                continue;
            const llvm::SparseBitVector<> &h = _pta.ptsOf(cs->getArgOperand(q));
            may |= h;
            if (h.count() == 1)
                mustAll |= h;
        }
        llvm::SparseBitVector<> must;
        for (uint32_t l : mustAll)
            if (!(l & sharedBit))
                must.set(l);

        // strong is defined at this cs as: one mtx in a singleton
        bool strong = acquired.count() == 1 &&
            _pta.objs[_pta.locs[acquired.find_first()].objectId].singleton;

        for (uint32_t t : _tr.getThreadsExecuting(c.site))
            addEdges(e, t, may, must, mustAll, {}, acquired, strong);
    }
    return true;
}

size_t LockOrder::getNumDistinctCycles(const std::vector<LockCycle> &cycles) const {
    std::set<std::vector<uint32_t>> seen;
    for (const LockCycle &c : cycles) {
        std::vector<uint32_t> locks;
        for (uint32_t k : c.edges)
            locks.push_back(_edges[k].from);
        std::rotate(locks.begin(), std::min_element(locks.begin(), locks.end()), locks.end());
        seen.insert(locks);
    }
    return seen.size();
}

/*
 * This is sorta Hall's Theorem if you think of a bipartite graph (e,l,x)
 *  ..where e is the set of lo edges in the cycle
 *          l is the universal set of thread instances
 *          x satisfies adjacenncy such that an edge k in e
 *            is connected to every instance belong to its thread class t(k)
 * so from here we sort of need to find the injective assignment f: e -> l such that f(k) in set of all instances of t(k) (ng(k)?)
 *
 * and thati njective mapping only exists iff every subset of edges s in e
 * |s| <= |ng(s)| where ng(s) is the colliection of sets ng(k) for k in s 
*/
bool LockOrder::assignableToDistinctThreads(const LockCycle &c) const {
    llvm::SmallVector<uint32_t, 4> single;
    for (uint32_t k : c.edges) {
        uint32_t t = _edges[k].thread;
        if (_tr.getAllThreads()[t].m == Count::W)
            continue;
        if (llvm::is_contained(single, t))
            return false;
        single.push_back(t);
    }
    return true;
}

bool LockOrder::gated(const LockCycle &c) const {
    llvm::SparseBitVector<> common = _edges[c.edges[0]].mustHeld;
    for (uint32_t k : c.edges)
        common &= _edges[k].mustHeld;
    return !common.empty();
}

/*
 * Structurally, this is tiernan's algo..but sort of augmented with maxlen and kcap.
 * i believe this is o((v+e)*walks)..if this becomes a problem, tarjan may help with this
*/
std::vector<LockCycle> LockOrder::cycles(unsigned maxLen) const {
    llvm::DenseMap<uint32_t, llvm::SmallVector<uint32_t, 4>> out;
    llvm::SmallVector<uint32_t, 16> nodes;

    for (uint32_t k = 0; k < _edges.size(); k++) {
        out[_edges[k].from].push_back(k);
        nodes.push_back(_edges[k].from);
    }
    llvm::sort(nodes);
    nodes.erase(std::unique(nodes.begin(), nodes.end()), nodes.end());

    const size_t kCap = 10000;
    std::vector<LockCycle> found;
    llvm::SmallVector<uint32_t, 4> path;

    // locks
    llvm::SmallVector<uint32_t, 4> onPath;

    std::function<void(uint32_t, uint32_t)> dfs = [&](uint32_t start, uint32_t at) {
        auto it = out.find(at);
        if (it == out.end())
            return;
        for (uint32_t k : it->second) {
            uint32_t next = _edges[k].to;
            if (next == start) {
                LockCycle c;
                c.edges.assign(path.begin(), path.end());
                c.edges.push_back(k);
                if (assignableToDistinctThreads(c) && !gated(c)) {
                    if (found.size() == kCap) { _truncated = true; return; }
                    found.push_back(std::move(c));
                }
                continue;
            }
            if (next < start || llvm::is_contained(onPath, next))
                continue;
            if (path.size() + 1 >= maxLen) {
                _truncated = true;
                continue;
            }
            path.push_back(k);
            onPath.push_back(next);
            dfs(start, next);
            path.pop_back();
            onPath.pop_back();
        }
    };

    for (uint32_t s : nodes) {
        onPath.assign({s});
        dfs(s, s);
    }
    return found;
}

/*
 * Handling recursive mutexes is interesting for C because there its done
 * through pthread_mutex_t initializer (or its attributes)..meaning
 * the recursive flag for operations.yaml can't differentiate between a
 * recursive/non-recursive mutex. 
 *
 * ..not really a problem for CXX because for that we actually have std::recursive_mutex
 * SO, its technically a matter of checking the mutex's attribute or initializer BUT
 * the initializer varies between ABI
 *
 * on glibc, PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP is an i32 at operand 4 of the inner struct
 * on osx, PTHREAD_RECURSIVE_MUTEX_INITIALIZER is a magic number 850045858 (0x32AAABA2)
 *
 * ..so thats not the only problem: we then have to consider pthread_mutex_init's attrs
 * if PTHREAD_MUTEX_RECURSIVE is used for pthread_mutexattr_settype(attr, type)
 * on glibc, the type is 1. on osx, type is 2 and you sort of gotta hope its a constantint
*/
bool LockOrder::isRecursiveMutex(uint32_t loc) const {
    for (const SyncEvent &e : _events)
        // trivial case of recursive key in yaml
        if (e.kind == SyncKind::LOCK && e.strong && e.lockLocation == loc && e.op && e.op->recursive)
            return true;

    const llvm::Module *m = _p.getInstructions().empty() ? nullptr : _p.getInstructions()[0]->getModule();

    bool darwin = m && llvm::Triple(m->getTargetTriple()).isOSDarwin();

    // glibc: type 1, darwin: type is 2
    const uint64_t kRecursiveType = darwin ? 2 : 1;

    const PtsObj &obj = _pta.objs[_pta.locs[loc].objectId];
    if (auto *gv = llvm::dyn_cast_or_null<llvm::GlobalVariable>(obj.site)) {
        if (gv->hasDefinitiveInitializer()) {
            if (auto *cs = llvm::dyn_cast<llvm::ConstantStruct>(gv->getInitializer())) {
                if (darwin) {
                    // darwin has a magic number as the first thing in the inner struct
                    if (auto *sig = llvm::dyn_cast<llvm::ConstantInt>(cs->getOperand(0)))
                        if (sig->getZExtValue() == 0x32AAABA2)
                            return true;
                } else if (auto *inner = llvm::dyn_cast<llvm::ConstantStruct>(cs->getOperand(0))) {
                    if (inner->getNumOperands() > 4)
                        if (auto *kind = llvm::dyn_cast<llvm::ConstantInt>(inner->getOperand(4)))
                            if (kind->getZExtValue() == 1)
                                return true;
                }
            }
        }
    }

    const auto &insts = _p.getInstructions();

    // so this gets a little weird because of pthread_mutex_init
    // but since thats the only case among c, rust, cxx..
    for (uint32_t i = 0; i < insts.size(); i++) {
        auto *init = llvm::dyn_cast<llvm::CallBase>(insts[i]);
        const llvm::Function *f = init ? init->getCalledFunction() : nullptr;

        if (!f || f->getName() != "pthread_mutex_init" || init->arg_size() < 2)
            continue;

        if (!_pta.ptsOf(init->getArgOperand(0)).test(loc))
            continue;

        const llvm::SparseBitVector<> &attr = _pta.ptsOf(init->getArgOperand(1));

        if (attr.empty())
            continue;

        for (uint32_t j = 0; j < insts.size(); j++) {
            auto *set = llvm::dyn_cast<llvm::CallBase>(insts[j]);
            const llvm::Function *g = set ? set->getCalledFunction() : nullptr;
            if (!g || g->getName() != "pthread_mutexattr_settype" || set->arg_size() < 2)
                continue;
            if (!_pta.ptsOf(set->getArgOperand(0)).intersects(attr))
                continue;
            auto *type = llvm::dyn_cast<llvm::ConstantInt>(set->getArgOperand(1));
            if (!type || type->getZExtValue() == kRecursiveType)
                return true;
        }
    }
    return false;
}
