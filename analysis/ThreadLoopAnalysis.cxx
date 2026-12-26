#include "ThreadResolver.h"
#include "analysis/SyncModel.h"
#include "program/OperationSummary.h"
#include "util/Debug.h"
#include "llvm/Analysis/InlineCost.h"
#include "llvm/Analysis/LoopInfo.h"
#include "llvm/Analysis/ScalarEvolution.h"
#include "llvm/Analysis/ScalarEvolutionExpressions.h"
#include "llvm/Analysis/TargetLibraryInfo.h"
#include "llvm/Analysis/AssumptionCache.h"
#include "llvm/IR/BasicBlock.h"
#include "llvm/IR/Dominators.h"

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
        if (!joinLP || joinCS->getFunction() != &f) {
            WARN("cant find join lp? {}", *joinCS);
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

            other = handle && handle->getType()->isPointerTy() ?
                llvm::dyn_cast<llvm::SCEVAddRecExpr>(se.getSCEV(const_cast<llvm::Value*>(handle))) : nullptr;

            // now, check if other's start and step rec matches the original's (are's).
            isValid = other && other->isAffine() && 
                other->getLoop() == joinLP &&
                other->getStart() == are->getStart() &&
                other->getStepRecurrence(se) == are->getStepRecurrence(se) &&
                !other->getStepRecurrence(se)->isZero();
        }

        // TODO: at this point, we need to check if someone interacts with the handle's locations
        //       at any point between the spawn and join

        if (isValid) {
            INFO("valid. barrier size = {}", barrier.size());
            t.aggregateJoined = true;
            t.joinBarrier = barrier;
            return;
        }

        // TODO: invalid?..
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
