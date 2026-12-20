#pragma once

#include "llvm/IR/Instruction.h"
#include "llvm/IR/Instructions.h"
#include "llvm/Support/AtomicOrdering.h"
#include <utility>

namespace AtomicUtil {
    
    static bool isRelease(llvm::AtomicOrdering o) {
        return o == llvm::AtomicOrdering::Release ||
            o == llvm::AtomicOrdering::AcquireRelease ||
            o == llvm::AtomicOrdering::SequentiallyConsistent;
    }

    static bool isAcquire(llvm::AtomicOrdering o) {
        return o == llvm::AtomicOrdering::Acquire ||
            o == llvm::AtomicOrdering::AcquireRelease ||
            o == llvm::AtomicOrdering::SequentiallyConsistent;
    }

    static std::pair<llvm::AtomicOrdering, llvm::AtomicOrdering> getOrderings(const llvm::Instruction *instr) {
        if (auto *s = llvm::dyn_cast<llvm::StoreInst>(instr))
            return {s->getOrdering(), llvm::AtomicOrdering::NotAtomic};
        if (auto *l = llvm::dyn_cast<llvm::LoadInst>(instr))
            return {l->getOrdering(), llvm::AtomicOrdering::NotAtomic};
        if (auto *r = llvm::dyn_cast<llvm::AtomicRMWInst>(instr))
            return {r->getOrdering(), llvm::AtomicOrdering::NotAtomic};
        if (auto *c = llvm::dyn_cast<llvm::AtomicCmpXchgInst>(instr))
            return {c->getSuccessOrdering(), c->getSuccessOrdering()};
        return {llvm::AtomicOrdering::NotAtomic, llvm::AtomicOrdering::NotAtomic};
    }
}
