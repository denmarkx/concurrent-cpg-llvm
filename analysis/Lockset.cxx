#include "Lockset.h"
#include "analysis/MemoryModel.h"
#include "analysis/SyncModel.h"
#include "program/CallGraph.h"
#include "program/OperationSummary.h"
#include "program/ProgramAnalysis.h"
#include "llvm/ADT/DenseSet.h"
#include "llvm/ADT/SparseBitVector.h"
#include "llvm/CodeGen/MachineInstr.h"
#include "llvm/IR/CFG.h"
#include "llvm/IR/DataLayout.h"
#include "llvm/IR/InstrTypes.h"
#include "llvm/IR/Instruction.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/PatternMatch.h"
#include "llvm/IR/Use.h"
#include <deque>
#include <optional>

void Accesses::add(Access access, const PointsToAnalysis &pta) {
    uint32_t k = _accesses.size();

    llvm::SmallDenseSet<uint32_t, 4> objs;
    for (uint32_t loc : access.locations)
        objs.insert(pta.locs[loc].objectId);

    for (uint32_t obj : objs)
        _byObject[obj].push_back(k);

    _accesses.push_back(std::move(access));
}

const llvm::MapVector<uint32_t, std::vector<uint32_t>>& Accesses::getByObject() const {
    return _byObject;
}

llvm::ArrayRef<Access> Accesses::all() const {
    return _accesses;
}

const Access& Accesses::operator[](uint32_t k) const {
    return _accesses[k];
}

Lockset::Lockset(const ProgramAnalysis &P, const PointsToAnalysis &PTA, const ThreadResolver &TR,
    const std::vector<SyncEvent> &events, const OperationIndex &S) :
    _p(P),
    _pta(PTA),
    _tr(TR),
    _events(events),
    _s(S),
    _summaries(P.getFunctions().size()),
    _entryState(P.getFunctions().size()),
    _blockIn(P.getNumBlocks())
{}

void Lockset::run() {
    const CallGraph &cg = _tr.getCallGraph();
    auto sccs = cg.sccsCallersFirst();

    for (auto it = sccs.rbegin(); it != sccs.rend(); it++) {
        const std::vector<uint32_t> &scc = *it;
        if (!cg.isRecursive(scc[0])) {
            _summaries[scc[0]] = summarize(scc[0]);
            continue;
        }

        LockSummary s;
        llvm::SparseBitVector<> unused;

        for (uint32_t f : scc)
            collect(f, s, unused);

        s.released = unused;
        for (uint32_t f : scc)
            _summaries[f] = s;

        // least fp over a component's members..which should be what it may still hold when it returns
        llvm::SparseBitVector<> exitMay;
        bool stable = false;

        for (size_t i=0; i < 16 && !stable; i++) {
            for (uint32_t f : scc)
                _summaries[f].mayHeldAtExit = exitMay;
            llvm::SparseBitVector<> next;

            for (uint32_t f : scc) {
                analyze(f, LockState::empty(), LockState{true, {}});
                for (uint32_t r : _p.getReturns(f)) {
                    if (auto st = _stateBeforeInstr.find(r); st != _stateBeforeInstr.end())
                    next |= st->second.may.s;
                }
            }

            next &= s.mayAcquire;
            stable = next == exitMay;
            exitMay = std::move(next);
        }

        for (uint32_t f : scc) {
            if (stable)
                _summaries[f].mayHeldAtExit = exitMay;
            else
                _summaries[f].mayHeldAtExit.reset();
        }
    }

    // Figure out what each thread holds at each access:
    const auto &threads = _tr.getAllThreads();
    if (threads.size() > 1 && threads.size() <= ThreadTopDownLimit) {
        for (const Thread &t : threads) {
            for (TwoState &e : _entryState)
                e = TwoState{};

            _stateBeforeInstr.clear();
            topDownAnalysis(t.entries);

            for (const auto &[instrId, st] : _stateBeforeInstr) {
                const llvm::Instruction *instr = _p.getInstructions()[instrId];
                if (!st.must.valid || !(
                    llvm::isa<llvm::LoadInst>(instr) ||
                    llvm::isa<llvm::StoreInst>(instr) ||
                    llvm::isa<llvm::CallBase>(instr) ||
                    llvm::isa<llvm::AtomicCmpXchgInst>(instr) ||
                    llvm::isa<llvm::AtomicRMWInst>(instr)
                    ))
                    continue;

                _mustByThread[instrId].push_back({t.id, st.must.s});
            }
        }

        for (TwoState &e : _entryState)
            e = TwoState{};
        _stateBeforeInstr.clear();
    }

    // then before building accs, we do td again
    std::vector<uint32_t> all;
    for (const Thread &t : threads)
        all.insert(all.end(), t.entries.begin(), t.entries.end());
    topDownAnalysis(all);

    buildAccesses();

    // finally, after we have accesses done, we just need to do assignments
    if (!_mustByThread.empty()) {
        for (size_t i=0; i < _acc.size(); i++) {
            Access &a = _acc.at(i);
            auto it = _mustByThread.find(a.instr);
            auto st = _stateBeforeInstr.find(a.instr);
            if (it == _mustByThread.end() || st == _stateBeforeInstr.end())
                continue;

            llvm::SparseBitVector<> extra = a.heldBefore;
            extra.intersectWithComplement(st->second.must.s);
            for (const auto &[t, m] : it->second) {
                llvm::SparseBitVector<> final = m;
                final |= extra;
                a.heldByThread.push_back({t, std::move(final)});
            }
        }
    }
}

void Lockset::topDownAnalysis(const std::vector<uint32_t> &entries) {
    const CallGraph &cg = _tr.getCallGraph();
    auto sccs = cg.sccsCallersFirst();

    for (uint32_t entry : entries)
        converge(_entryState[entry], LockState::empty(), LockState::empty());

    for (const std::vector<uint32_t> &scc : sccs) {
        // calls inside a recursive component are not really met into the entry states.
        // every member starts with no lock held and every lock the component may tae.
        if (cg.isRecursive(scc[0])) {
            bool stable = false;
            for (size_t i=0; i < 16; i++) {
                stable = true;

                for (uint32_t f : scc) {
                    if (_entryState[f].must.valid)
                        analyze(f, _entryState[f].must, _entryState[f].may);
                }

                for (uint32_t f : scc) {
                    for (const CallEdge &e : cg.edgesFrom(f)) {
                        if (e.viaPrimitive || !llvm::is_contained(scc, e.callee))
                            continue;

                        auto st = _stateBeforeInstr.find(e.site);
                        if (st != _stateBeforeInstr.end() && converge(_entryState[e.callee], st->second.must, st->second.may))
                            stable = false;
                    }
                }
            }

            if (!stable) {
                for (uint32_t f : scc) {
                    _entryState[f].must = LockState::empty();
                    _entryState[f].may.valid = true;
                    _entryState[f].may.s |= _summaries[f].mayAcquire;
                }
            }

            for (uint32_t f : scc) {
                if (!_entryState[f].must.valid)
                    continue;
                analyze(f, _entryState[f].must, _entryState[f].may);

                // converge if cs is reachable:
                for (const CallEdge &e : cg.edgesFrom(f)) {
                    if (e.viaPrimitive)
                        continue;

                    auto st = _stateBeforeInstr.find(e.site);
                    if (st != _stateBeforeInstr.end())
                        converge(_entryState[e.callee], st->second.must, st->second.may);
                }
            }
        }
    }
}

void Lockset::stateTransfer(uint32_t instrId, LockState& must, LockState &may) const {
    bool any = false;

    for (const SyncEvent &e : getEventsAt(_events, instrId)) {
        any = true;

        if (e.kind == SyncKind::LOCK) {
            if (e.strong)
                must.s.set(e.lockLocation);
            may.s |= e.locations;
        } else if (e.kind == SyncKind::UNLOCK) {
            llvm::SparseBitVector<> withShared = e.locations;
            for (uint32_t l : e.locations)
                withShared.set(l | 1u << 31);
            must.s.intersectWithComplement(withShared);
            for (uint32_t l : e.locations)
                may.s.reset(l);
        } else if (e.kind == SyncKind::RDLOCK) {
            if (e.strong)
                must.s.set(e.lockLocation | 1u << 31);
            may.s |= e.locations;
        }
    }

    if (!any && llvm::isa<llvm::CallBase>(_p.getInstructions()[instrId])) {
        auto tgts = _pta.callTgts.lookup(instrId);
        bool first = true;

        LockState mustO = must;
        LockState mayO = may;
        for (const llvm::Function *f : tgts) {
            LockState mt = mustO;
            LockState my = mayO;

            if (!f->isDeclaration()) {
                // good to apply the summ
                const LockSummary &sumForF = _summaries[_p.getFuncId(f)];
                mt.s.intersectWithComplement(sumForF.mayRelease);
                mt.s |= sumForF.heldAtExit;
                my.s.intersectWithComplement(sumForF.released);
                my.s |= sumForF.mayHeldAtExit ? *sumForF.mayHeldAtExit : sumForF.mayAcquire;

                auto *cs = llvm::cast<llvm::CallBase>(_p.getInstructions()[instrId]);
                for (const LockParam &q : sumForF.paramRelease) {
                    llvm::SparseBitVector<> locs = atCallSite(*cs, q);
                    for (uint32_t l : locs) {
                        mt.s.reset(l);
                        mt.s.reset(l | sharedBit);
                    }

                    for (uint32_t l : locs)
                        my.s.reset(l);
                }

                for (const LockParam &q : sumForF.paramAcquire)
                    my.s |= atCallSite(*cs, q);

            } else if (!_s.lookup(*f) && !_s.isPure(*f)) {
                // handles non-described externals
                auto *cb = llvm::cast<llvm::CallBase>(_p.getInstructions()[instrId]);
                for (const llvm::Use &a : cb->args()) {
                    if (a->getType()->isPointerTy()) {
                        for (uint32_t l : _pta.ptsOf(a)) {
                            mt.s.reset(l);
                            mt.s.reset(l | sharedBit);
                        }
                    }
                }
            }

            if (first) {
                must = mt;
                may = my;
                first = false;
            } else {
                must.s &= mt.s;
                may.s |= my.s;
            }
        }
    }
}

void Lockset::collect(uint32_t funcId, LockSummary &s, llvm::SparseBitVector<> &strongUnlocks) const {
    for (uint32_t i = _p.getFunctions()[funcId].startInstr; i < _p.getFunctions()[funcId].endInstr; i++) {
        for (const SyncEvent &e : getEventsAt(_events, i)) {
            if (e.op && e.op->event == Event::COND_WAIT)
                continue;

            bool isLockOp = e.kind == SyncKind::LOCK ||
                e.kind == SyncKind::UNLOCK ||
                e.kind == SyncKind::TRYLOCK ||
                e.kind == SyncKind::RDLOCK;

            if (auto p = getEventParam(e); p && isLockOp) {
                auto &list = e.kind == SyncKind::UNLOCK ? s.paramRelease : s.paramAcquire;

                if (!llvm::is_contained(list, *p))
                    list.push_back(*p);
                continue;
            }

            if (e.kind == SyncKind::LOCK || e.kind == SyncKind::TRYLOCK || e.kind == SyncKind::RDLOCK)
                s.mayAcquire |= e.locations;

            if (e.kind == SyncKind::UNLOCK) {
                llvm::SparseBitVector<> withSharedLocs;
                for (uint32_t l : e.locations) {
                    withSharedLocs.set(l);
                    withSharedLocs.set(l | 1u << 31);
                    strongUnlocks.set(l);
                }

                s.mayRelease |= withSharedLocs;
            }
        }
    }

    for (const CallEdge &e : _tr.getCallGraph().edgesFrom(funcId)) {
        if (e.viaPrimitive)
            continue;

        const LockSummary &c = _summaries[e.callee];
        s.mayAcquire |= c.mayAcquire;

        for (uint32_t l : c.mayRelease) 
            s.mayRelease.set(l);

        // the callee's parameter locks
        if (auto *cs = llvm::dyn_cast<llvm::CallBase>(_p.getInstructions()[e.site])) {
            for (int release = 0; release < 2; release++) {
                for (const LockParam &q : release ? c.paramRelease : c.paramAcquire) {
                    if (q.param >= cs->arg_size())
                        continue;

                    const llvm::Value *v = cs->getArgOperand(q.param);
                    const llvm::DataLayout &dl = cs->getModule()->getDataLayout();
                    llvm::APInt off(dl.getIndexTypeSizeInBits(v->getType()), 0);
                    auto *a = llvm::dyn_cast<llvm::Argument>(v->stripAndAccumulateConstantOffsets(dl, off, true));
                    auto &list = release ? s.paramRelease : s.paramAcquire;

                    if (a && !off.isNegative() && a->getParent() == _p.getFunctions()[funcId].f) {
                        LockParam up{a->getArgNo(), off.getZExtValue() + q.offset};
                        if (!llvm::is_contained(list, up))
                            list.push_back(up);
                    } else {
                        llvm::SparseBitVector<> locs = atCallSite(*cs, q);
                        if (release) {
                            for (uint32_t l : locs) {
                                s.mayRelease.set(l);
                                s.mayRelease.set(l | sharedBit);
                            }
                        } else {
                            s.mayAcquire |= locs;
                        }
                    }
                }
            }
        }

        for (uint32_t l : c.released)
            strongUnlocks.set(l);
    }
}

void Lockset::analyze(uint32_t funcId, const LockState &must, const LockState &may) {
    const FunctionInfo &fi = _p.getFunctions()[funcId];

    for (uint32_t b = fi.startBlock; b < fi.endBlock; b++)
        _blockIn[b] = {};

    _blockIn[fi.startBlock] = {must, may};

    std::deque<uint32_t> work;
    work.push_back(fi.startBlock);

    while (!work.empty()) {
        uint32_t b = work.front();
        work.pop_front();

        auto [m, y] = _blockIn[b];
        for (uint32_t i = _p.getBlock(b).startInstr; i <= _p.getBlock(b).endInstr; i++) {
            stateTransfer(i, m, y);
        }

        unsigned int k=0;
        for (const llvm::BasicBlock *bb : llvm::successors(_p.getBlock(b).bb)) {
            LockState em = m;
            LockState ey = y;
            edgeTransfer(_p.getBlock(b).endInstr, k++, em, ey);

            uint32_t blockId = _p.getBlock(bb);
            if (converge(_blockIn[blockId], em, ey))
                work.push_back(blockId);
        }
    }

    // now that (hopefully) everything has converged, we do a second pass.
    // this couldnt be done until the lattice was at a fp.
    for (uint32_t b = _p.getFunctions()[funcId].startBlock; b < _p.getFunctions()[funcId].endBlock; b++) {
        if (!_blockIn[b].must.valid)
            continue;

        auto [m, y] = _blockIn[b];
        for (uint32_t i = _p.getBlock(b).startInstr; i <= _p.getBlock(b).endInstr; i++) {
            const llvm::Instruction *instr = _p.getInstructions()[i];
            if (llvm::isa<llvm::CallBase, llvm::LoadInst, llvm::StoreInst, llvm::ReturnInst, llvm::AtomicCmpXchgInst, llvm::AtomicRMWInst>(instr))
                _stateBeforeInstr[i] = {m, y};
            stateTransfer(i, m, y);
        }
    }
}

LockSummary Lockset::summarize(uint32_t funcId) {
    LockSummary s;
    llvm::SparseBitVector<> strongUnlocks;

    collect(funcId, s, strongUnlocks);
    analyze(funcId, LockState::empty(), LockState{true, strongUnlocks});

    bool first = true;
    llvm::SparseBitVector<> mayAtExit;
    for (uint32_t r : _p.getReturns(funcId)) {
        auto st = _stateBeforeInstr.find(r);
        if (st == _stateBeforeInstr.end())
            continue;

        if (first) {
            s.heldAtExit = st->second.must.s;
            first = false;
        } else {
            s.heldAtExit &= st->second.must.s;
        }
        mayAtExit |= st->second.may.s;
    }

    s.released = strongUnlocks;
    s.released.intersectWithComplement(mayAtExit);

    analyze(funcId, LockState::empty(), LockState{true, {}});

    llvm::SparseBitVector<> takenAtExit;
    for (uint32_t r : _p.getReturns(funcId)) {
        if (auto st = _stateBeforeInstr.find(r); st != _stateBeforeInstr.end())
        takenAtExit |= st->second.may.s;
    }
    s.mayHeldAtExit = s.mayAcquire & takenAtExit;

    return s;
}

void Lockset::edgeTransfer(uint32_t instrId, unsigned int succIdx, LockState &must, LockState &may) {
    // A trylock acquires only on the edge wheres its result is success.
    // so this is brought by the flow of br, icmp eq or ne on that trylock, 0.
    auto *br = llvm::dyn_cast<llvm::BranchInst>(_p.getInstructions()[instrId]);
    if (!br || !br->isConditional())
        return;

    // Since we run mem2reg..the condition should still be an i1.
    const llvm::Value *c = br->getCondition();
    const llvm::CallBase *call = nullptr;
    bool callNZ  = false;

    if ((call = llvm::dyn_cast<llvm::CallBase>(c))) {
        callNZ = succIdx == 0;
    } else {
        // Since we aren't directly in a call, we can assume that we're in an icmp instruction..
        auto *cmp = llvm::dyn_cast<llvm::ICmpInst>(c);
        if (!cmp || !llvm::PatternMatch::match(cmp->getOperand(1), llvm::PatternMatch::m_Zero()))
            return;

        // From there, it's plausible to assume we can get the call.
        call = llvm::dyn_cast<llvm::CallBase>(cmp->getOperand(0)->stripPointerCasts());
        if (auto *z = llvm::dyn_cast<llvm::ZExtInst>(cmp->getOperand(0)))
            // ..perhaps it got widened?
            call = llvm::dyn_cast<llvm::CallBase>(z->getOperand(0));

        bool eq = cmp->getPredicate() == llvm::ICmpInst::ICMP_EQ;
        if (!eq && cmp->getPredicate() != llvm::ICmpInst::ICMP_NE)
            return;
        callNZ = (succIdx == 0) != eq;
    }

    uint32_t callId = call ? _p.getInstrId(call) : ~0u;
    if (callId == ~0u)
        return;

    const SyncEvent *e = nullptr;
    for (const SyncEvent &x : getEventsAt(_events, callId)) {
        if (x.kind == SyncKind::TRYLOCK)
            e = &x;
    }

    if (!e)
        return;

    // success: zero (posix trylock, c11 trylock) or nonzero (win32, c++ try_lock, etc.)
    if (callNZ != e->op->nonZeroSuccess)
        return;

    // TODO: Rust returns a Result<>

    if (e->strong)
        must.s.set(e->lockLocation);
    may.s |= e->locations;
}

bool Lockset::converge(TwoState &states, const LockState &must, const LockState &may) {
    bool changed = false;

    // x = x on T
    if (!states.must.valid) {
        states.must = must;
        changed = true;
    } else {
        llvm::SparseBitVector<> x = states.must.s;
        x &= must.s; // intersection
        if (x != states.must.s) {
            states.must.s = std::move(x);
            changed = true;
        }
    }

    // bottom x = x
    if (!states.may.valid) {
        states.may = may;
        changed = true;
    } else {
        changed |= (states.may.s |= may.s);
    }

    return changed;
}

void Lockset::buildAccesses() {
    const llvm::DataLayout &layout = _p.m->getDataLayout();
    for (uint32_t i=0; i < _p.getInstructions().size(); i++) {
        const llvm::Instruction *instr = _p.getInstructions()[i];
        const llvm::Value *ptr = llvm::getLoadStorePointerOperand(instr);

        if (_tr.getThreadsExecuting(i).empty()) {
            continue;
        }

        llvm::Type *ty = nullptr;
        Access access{};
        access.instr = i;

        if (auto *load = llvm::dyn_cast<llvm::LoadInst>(instr)) {
            ty = load->getType();
            access.atomic = load->isAtomic();
            access.isRead = true;
        }

        else if(auto *store = llvm::dyn_cast<llvm::StoreInst>(instr)) {
            ty = store->getValueOperand()->getType();
            access.isWrite = true;
            access.atomic = store->isAtomic();
        }

        else if (auto *rmw = llvm::dyn_cast<llvm::AtomicRMWInst>(instr)) {
            ptr = rmw->getPointerOperand();
            ty = rmw->getType();
            access.isWrite = true;
            access.isRead = true;
            access.atomic = true;
        }

        else if (auto *cxhg = llvm::dyn_cast<llvm::AtomicCmpXchgInst>(instr)) {
            ptr = cxhg->getPointerOperand();
            ty = cxhg->getCompareOperand()->getType();
            access.isWrite = true;
            access.isRead = true;
            access.atomic = true;
        }

        else continue;

        auto state = _stateBeforeInstr.find(i);
        if (state == _stateBeforeInstr.end())
            continue;

        access.locations = _pta.ptsOf(ptr);
        access.size = layout.getTypeStoreSize(ty);
        access.heldBefore = state->second.must.s;
        _acc.add(std::move(access), _pta);
    }
}

const Accesses& Lockset::getAccesses() const {
    return _acc;
}

static const llvm::SparseBitVector<> kNoLocks;

const llvm::SparseBitVector<> &Lockset::getMustAt(uint32_t instrId) const {
    auto it = _stateBeforeInstr.find(instrId);
    return it == _stateBeforeInstr.end() ? kNoLocks : it->second.must.s;
}

const llvm::SparseBitVector<> &Lockset::getMayAt(uint32_t instrId) const {
    auto it = _stateBeforeInstr.find(instrId);
    return it == _stateBeforeInstr.end() ? kNoLocks : it->second.may.s;
}

std::optional<LockParam> Lockset::getEventParam(const SyncEvent &e) const {
    if (!e.op)
        return std::nullopt;

    const std::optional<ArgRef> &m = e.op->event == Event::COND_WAIT ? (*e.op)[Role::MUTEX] : (*e.op)[Role::OBJECT];
    auto *cb = llvm::dyn_cast<llvm::CallBase>(_p.getInstructions()[e.instr]);
    if (!m || !cb || m->deref || m->index >= cb->arg_size())
        return std::nullopt;

    const llvm::Value *v = cb->getArgOperand(m->index);
    const llvm::DataLayout &dl = cb->getModule()->getDataLayout();
    llvm::APInt off(dl.getIndexTypeSizeInBits(v->getType()), 0);
    auto *a = llvm::dyn_cast<llvm::Argument>(v->stripAndAccumulateConstantOffsets(dl, off, true));

    if (!a || off.isNegative())
        return std::nullopt;
    uint32_t f = _p.getFuncId(a->getParent());

    for (const Thread &t : _tr.getAllThreads())
        if (llvm::is_contained(t.entries, f))
            return std::nullopt;

    if (_tr.getCallGraph().edgesInto(f).empty() ||
        llvm::any_of(_tr.getCallGraph().edgesInto(f), [](const CallEdge &c) {
            return c.viaPrimitive;
        }))
        return std::nullopt;

    return LockParam{a->getArgNo(), off.getZExtValue()};
}

llvm::SparseBitVector<> Lockset::atCallSite(const llvm::CallBase &cs, const LockParam &p) const {
    llvm::SparseBitVector<> out;
    if (p.param >= cs.arg_size())
        return out;

    for (uint32_t l : _pta.ptsOf(cs.getArgOperand(p.param))) {
        const PtsObj &o = _pta.objs[_pta.locs[l].objectId];
        uint32_t m = p.offset ? _pta.findLoc(_pta.locs[l].objectId, _pta.locs[l].offset + p.offset) : l;

        if (m != ~0u)
            out.set(m);
        else if (o.collapsed || o.kind == ObjectKind::UNIVERSAL)
            out.set(l);
    }
    return out;
}
