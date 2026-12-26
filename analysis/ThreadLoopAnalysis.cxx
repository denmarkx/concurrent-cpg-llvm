#include "ThreadResolver.h"
#include "analysis/SyncModel.h"
#include "program/OperationSummary.h"
#include "util/Debug.h"
#include "llvm/ADT/BitVector.h"
#include "llvm/Analysis/InlineCost.h"
#include "llvm/Analysis/LoopInfo.h"
#include "llvm/Analysis/ScalarEvolution.h"
#include "llvm/Analysis/ScalarEvolutionExpressions.h"
#include "llvm/Analysis/TargetLibraryInfo.h"
#include "llvm/Analysis/AssumptionCache.h"
#include "llvm/IR/BasicBlock.h"
#include "llvm/IR/Dominators.h"
#include "llvm/IR/IntrinsicInst.h"
#include "llvm/Analysis/CFG.h"

/*
 * Once the join loop exits, all instances are joined if
 *  a. spawn's handle addr is affine rec. of spawn's inner most loop
 *     and join's handle addr is affine rec of join's inner most loop
 *  b. join loops runs at least as many iters as spawn loop
 *  c. join loop has 1 exit and join executes in every iter
 *  d. two loops are siblings and spawn loop's header dominates join loop's
 *  e. no memory sideeffect to the handle array betwen spawn and join
 *  f. every path from spawn to a ret passes the join loop's exit.
 *
 * i am unfamiliar with the specifics of scalar evolution, so notes:
 * https://llvm.org/devmtg/2018-04/slides/Absar-ScalarEvolution.pdf
 * https://www.npopov.com/2023/10/03/LLVM-Scalar-evolution.html
 * https://llvm.org/devmtg/2009-10/ScalarEvolutionAndLoopOptimization.pdf
*/
void ThreadResolver::resolveJoin(Thread &t) {
    INFO("resolveJoin");
    if (t.site == ~0u)
        return;

    const SyncEvent *spawn = nullptr;
    for (const SyncEvent &e : getEventsAt(_syncEvents, t.site))
        if (e.kind == SyncKind::SPAWN)
            spawn = &e;

    if (!spawn || !spawn->op)
        return;
    INFO("found spawn");

    const auto *scs = llvm::dyn_cast<llvm::CallBase>(_p.getInstructions()[t.site]);
    const auto &ho = (*spawn->op)[Role::HANDLE_OUT];

    if (!scs || !ho || ho->index == ArgRef::kRet || ho->deref || ho->index >= scs->arg_size())
        return;
    INFO("found spawn cs and handle out");

    llvm::Function &f = const_cast<llvm::Function&>(*scs->getFunction());
    std::unique_ptr<ThreadLoopAnalysis> &la = _loopAnalyses[&f];
    if (!la)
        la = std::make_unique<ThreadLoopAnalysis>(f);

    llvm::DominatorTree &dt = la->dom;
    llvm::LoopInfo &loopInfo = la->loopInfo;
    llvm::ScalarEvolution &se = la->se;
    llvm::Loop *lp = loopInfo.getLoopFor(scs->getParent());
    if (!lp)
        return;

    // scalar ev on the cs's arg op for the handle idx
    const llvm::SCEV *hs = se.getSCEV(
        const_cast<llvm::Value*>(scs->getArgOperand(ho->index))
    );

    // {base, +, step}?
    const auto *are = llvm::dyn_cast<llvm::SCEVAddRecExpr>(hs);
    const llvm::SCEV *ts = se.getBackedgeTakenCount(lp);

    for (const SyncEvent &e : _syncEvents) {
        if (e.kind != SyncKind::JOIN || !e.op || !mayJoin(e, t))
            continue;
        const auto *joinCS = llvm::dyn_cast<llvm::CallBase>(_p.getInstructions()[e.instr]);
        if (!joinCS || joinCS->getFunction() != &f)
            continue;

        llvm::errs() << *joinCS << "\n";
        llvm::Loop *joinLP = loopInfo.getLoopFor(joinCS->getParent());
        if (!joinLP || joinLP == lp || joinLP->contains(lp) || lp->contains(joinLP)){
            continue;
        }

        llvm::SmallVector<llvm::BasicBlock*, 4> exits;
        joinLP->getExitBlocks(exits);
        if (exits.empty() || !isBarrierOnEveryPath(scs, exits))
            continue;

        llvm::SmallVector<uint32_t, 2> barrier;
        for (llvm::BasicBlock *x : exits)
            barrier.push_back(_p.getInstrId(&*x->getFirstNonPHIOrDbg()));

        bool isValid = are && are->isAffine() &&
            are->getLoop() == lp &&
            lp->getParentLoop() == joinLP->getParentLoop() &&
            dt.dominates(lp->getHeader(), joinLP->getHeader());

        const llvm::SCEVAddRecExpr *other = nullptr;
        if (isValid) {
            const auto &handleIn = (*e.op)[Role::HANDLE_IN];
            const llvm::Value *handle = handleIn && handleIn->index < joinCS->arg_size() ?
                joinCS->getArgOperand(handleIn->index) : nullptr;

            // next condition is checking if pthread_join(arr[i]) passes
            // the handle loaded in..
            if (const auto *load = llvm::dyn_cast_or_null<llvm::LoadInst>(handle)) {
                handle = load->getPointerOperand();
                INFO("handle = {}", *handle);
            }

            // handle =   %15 = getelementptr inbounds [4 x ptr], ptr %1, i64 0, i64 %14

            other = handle && handle->getType()->isPointerTy() ?
                llvm::dyn_cast<llvm::SCEVAddRecExpr>(se.getSCEV(const_cast<llvm::Value*>(handle))) : nullptr;

            // now, check if other's start and step rec matches the original's (are's).
            isValid = other && other->isAffine() && 
                other->getLoop() == joinLP &&
                other->getStart() == are->getStart() &&
                other->getStepRecurrence(se) == are->getStepRecurrence(se) &&
                !other->getStepRecurrence(se)->isZero();
        }

        // join loops iterations compared to spawn loop's
        if (isValid) {
            const llvm::SCEV *tj = se.getBackedgeTakenCount(joinLP);
            const auto *cs = llvm::dyn_cast<llvm::SCEVConstant>(ts);
            const auto *cj = llvm::dyn_cast<llvm::SCEVConstant>(tj);
            isValid = !llvm::isa<llvm::SCEVCouldNotCompute>(ts) &&
                !llvm::isa<llvm::SCEVCouldNotCompute>(ts) &&
                (ts == tj || (cs && cj && cj->getAPInt().uge(cs->getAPInt())));
        }

        // check exit count and if the join runs every iter
        if (isValid) {
            isValid = exits.size() == 1 &&
                joinLP->getExitingBlock() &&
                joinLP->getLoopLatch() &&
                dt.dominates(joinCS->getParent(), joinLP->getLoopLatch());
        }

        if (isValid)
            isValid = !isHandleMutated(t, scs, joinCS);

        if (isValid) {
            INFO("valid. barrier size = {}", barrier.size());
            t.aggregateJoined = true;
            t.joinBarrier = barrier;
            return;
        }
    }
}

bool ThreadResolver::isBarrierOnEveryPath(const llvm::Instruction *site, llvm::ArrayRef<llvm::BasicBlock*> barrier) const {
    bool skipUnwind = _s.getExceptionPolicy(*site->getFunction()) != ExceptionPolicy::UNWIND;
    llvm::SmallPtrSet<const llvm::BasicBlock*, 32> seen;
    llvm::SmallVector<const llvm::BasicBlock*, 16> work;

    work.push_back(site->getParent());
    while (!work.empty()) {
        const llvm::BasicBlock *bb = work.pop_back_val();
        if (llvm::is_contained(barrier, bb) || !seen.insert(bb).second)
            continue;
        if (llvm::isa<llvm::ReturnInst>(bb->getTerminator()))
            return false;
        auto *inv = llvm::dyn_cast<llvm::InvokeInst>(bb->getTerminator());
        for (const llvm::BasicBlock *n : llvm::successors(bb)) {
            if (n->isLandingPad() && (skipUnwind || (inv && inv->doesNotThrow())))
                continue;
            work.push_back(n);
        }
    }

    return true;
}

/*
 * T if a store, memcpy, memset, memmove, no-op decl call mutates the handle locations
 * only between a spawn and join instr.
*/
bool ThreadResolver::isHandleMutated(const Thread &t, const llvm::Instruction *spawn, const llvm::Instruction *join) const {
    const auto &insts = _p.getInstructions();
    const llvm::Function *sf = spawn->getFunction();
    uint32_t sfId = _p.getFuncId(sf);
    uint32_t spawnId = _p.getInstrId(spawn);
    uint32_t joinId = _p.getInstrId(join);

    // funcs that might run between spawn and join
    llvm::BitVector between(_p.getFunctions().size());
    llvm::SmallVector<uint32_t, 16> work;

    for (const CallEdge &e : _callGraph.edgesFrom(sfId)) {
        if (e.viaPrimitive || e.site == spawnId || e.site == joinId || between.test(e.callee))
            continue;

        const llvm::Instruction *c = insts[e.site];
        if (llvm::isPotentiallyReachable(spawn, c) && llvm::isPotentiallyReachable(c, join)) {
            between.set(e.callee);
            work.push_back(e.callee);
        }
    }

    // the same goes for threads that might be between spawn and join
    // but we don't really need to go down the cfg for this one
    for (const Thread &x : _threads) {
        if (x.id != t.parent) {
            for (uint32_t f=0; f < x.exec.size(); f++) {
                if (x.exec[f] != Count::Zero && !between.test(f)) {
                    between.set(f);
                    work.push_back(f);
                }
            }
        }
    }

    // but we have to prune:
    while (!work.empty()) {
        uint32_t f = work.pop_back_val();
        for (const CallEdge &e : _callGraph.edgesFrom(f)) {
            if (!e.viaPrimitive && !between.test(e.callee)) {
                between.set(e.callee);
                work.push_back(e.callee);
            }
        }
    }

    for (uint32_t i = 0; i < insts.size(); i++) {
        const llvm::Instruction *I = insts[i];
        if (I == join || _s.lookup(*I->getFunction()))
            continue;

        uint32_t fn = _p.getFunctionByInstrId(i);

        // ignore instrs that arent found between spawn/join
        if (fn == sfId ? !(llvm::isPotentiallyReachable(spawn, I) && llvm::isPotentiallyReachable(I, join)) : !between.test(fn))
            continue;

        llvm::SmallVector<const llvm::Value *, 4> written;

        // anotheer spawn in handle?
        if (i != t.site) {
            for (const SyncEvent &e : getEventsAt(_syncEvents, i)) {
                if (e.kind == SyncKind::SPAWN && (*e.op)[Role::HANDLE_OUT] &&
                    e.locations.intersects(t.handleLocs))
                    return true;
            }
        }

        if (auto *store = llvm::dyn_cast<llvm::StoreInst>(I))
            written.push_back(store->getPointerOperand());
        else if (auto *mem = llvm::dyn_cast<llvm::MemIntrinsic>(I))
            written.push_back(mem->getRawDest());
        else if (auto *cs = llvm::dyn_cast<llvm::CallBase>(I)) {
            const llvm::Function *callee = cs->getCalledFunction();
            if (!callee || !callee->isDeclaration() || callee->isIntrinsic() || _s.lookup(*callee) ||
                callee->onlyReadsMemory())
                continue;
            for (const llvm::Use &a : cs->args())
                if (a->getType()->isPointerTy() && !cs->onlyReadsMemory(a.getOperandNo()))
                    written.push_back(a.get());
        }

        if (written.empty())
            continue;

        for (const llvm::Value *w : written)
            if (_pta.ptsOf(w).intersects(t.handleLocs))
                return true;
    }

    return false;
}
