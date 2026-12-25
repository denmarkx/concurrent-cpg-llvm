#pragma once

#include "llvm/Analysis/InlineCost.h"
#include "llvm/Analysis/LoopInfo.h"
#include "llvm/Analysis/ScalarEvolution.h"
#include "llvm/Analysis/TargetLibraryInfo.h"
#include "llvm/Analysis/AssumptionCache.h"
#include "llvm/IR/Dominators.h"
#include "llvm/TargetParser/Triple.h"

struct ThreadLoopAnalysis {
    llvm::DominatorTree dom;
    llvm::LoopInfo loopInfo;
    llvm::TargetLibraryInfoImpl tgtI;
    llvm::TargetLibraryInfo tgt;
    llvm::AssumptionCache aCache;
    llvm::ScalarEvolution se;

    explicit ThreadLoopAnalysis(llvm::Function &f):
        dom(f),
        loopInfo(dom),
        tgtI(llvm::Triple(f.getParent()->getTargetTriple())),
        tgt(tgtI),
        aCache(f),
        se(f, tgt, aCache, dom, loopInfo) {}
};