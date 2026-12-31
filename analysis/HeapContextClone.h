#pragma once

#include "program/OperationSummary.h"
#include "llvm/ADT/StringRef.h"
#include "llvm/Analysis/ValueTracking.h"
#include "llvm/Transforms/Utils/ValueMapper.h"
#include "llvm/Transforms/Utils/Cloning.h"

namespace HeapContext {

    static const char *libcAllocators[] = {
        "malloc",
        "calloc",
        "realloc",
        "reallocf",
        "strdup",
        "strndup",
        "aligned_alloc",
        "valloc",
        "memalign",
        "_Znwm",
        "_Znam",
        "_ZnwmRKSt9nothrow_t",
        "_ZnamRKSt9nothrow_t",
        "__rust_alloc",
        "__rust_alloc_zeroed",
        "__rust_realloc"
    };

    static bool lookupName(const char *table[], const char *str) {
      for (unsigned i = 0; table[i] != nullptr; ++i) {
        if (strcmp(table[i], str) == 0)
          return true;
      }
      return false;
    }

    static bool isLibcAllocator(llvm::StringRef str) {
        return lookupName(libcAllocators, str.str().c_str());
    }

    inline void returnedSources(const llvm::Value *v, llvm::SmallPtrSetImpl<const llvm::Value *> &seen,
      llvm::SmallVectorImpl<const llvm::CallBase *> &calls, bool &other) {
      if (!seen.insert(v).second)
          return;
      v = v->stripPointerCasts();
      if (auto *phi = llvm::dyn_cast<llvm::PHINode>(v)) {
          for (const llvm::Value *in : phi->incoming_values())
              returnedSources(in, seen, calls, other);
      } else if (auto *sel = llvm::dyn_cast<llvm::SelectInst>(v)) {
          returnedSources(sel->getTrueValue(), seen, calls, other);
          returnedSources(sel->getFalseValue(), seen, calls, other);
      } else if (auto *gep = llvm::dyn_cast<llvm::GetElementPtrInst>(v)) {
          returnedSources(gep->getPointerOperand(), seen, calls, other);
      } else if (auto *cb = llvm::dyn_cast<llvm::CallBase>(v)) {
          calls.push_back(cb);
      } else if (!llvm::isa<llvm::ConstantPointerNull>(v)) {
          other = true;
      }
    }

    inline llvm::StringRef getOriginalNameFromClone(const llvm::Function &f) {
        llvm::StringRef n = f.getName();
        size_t k = n.rfind(".clone");
        return k == llvm::StringRef::npos ? n : n.take_front(k);
    }

    inline bool linksHeap(const llvm::Function &f) {
        for (const llvm::BasicBlock &b : f)
            for (const llvm::Instruction &i : b)
                if (auto *st = llvm::dyn_cast<llvm::StoreInst>(&i)) {
                    if (!st->getValueOperand()->getType()->isPointerTy())
                        continue;

                    const llvm::Value *at = llvm::getUnderlyingObject(st->getPointerOperand());
                    if (llvm::isa<llvm::LoadInst>(at) || llvm::isa<llvm::Argument>(at))
                        return true;
                }
        return false;
    }

    inline unsigned int cloneAllocatingFunctions(llvm::Module &m, const OperationIndex &s) {
        const unsigned maxSites = 32;
        const unsigned maxClones = 512;
        const unsigned maxLinkerSize = 300;
        unsigned int made = 0;

        // allocating: retvals that are the result of an allocation
        llvm::SmallPtrSet<const llvm::Function *, 32> allocating;
        llvm::SmallPtrSet<const llvm::Function *, 32> onlyAllocations;

        auto allocates = [&](const llvm::Function *c) {
            return c && (lookupName(libcAllocators, c->getName().str().c_str()) || s.isAllocator(*c) || allocating.contains(c));
        };

        // only need to follow the flow of retvals here..i think
        auto computeAllocating = [&]() {
            bool changed = true;
            while (changed) {
                changed = false;
                for (const llvm::Function &f : m) {
                    if (f.isDeclaration() || !f.getReturnType()->isPointerTy() || allocating.contains(&f))
                        continue;

                    llvm::SmallPtrSet<const llvm::Value *, 16> seen;
                    llvm::SmallVector<const llvm::CallBase *, 4> calls;

                    bool other = false;
                    for (const llvm::BasicBlock &b : f)
                        if (auto *r = llvm::dyn_cast<llvm::ReturnInst>(b.getTerminator()); r && r->getReturnValue())
                            returnedSources(r->getReturnValue(), seen, calls, other);

                    bool any = false;
                    bool all = !other;

                    for (const llvm::CallBase *cb : calls) {
                        bool a = allocates(cb->getCalledFunction());
                        any |= a;
                        all &= a;
                    }

                    if (any) {
                        allocating.insert(&f);
                        if (all)
                            onlyAllocations.insert(&f);
                        changed = true;
                    }
                }
            }
        };

        // this is done twice because a clone's clals to another allocating func are call sites of their own
        for (unsigned round = 0; round < 2 && made < maxClones; round++) {
            computeAllocating();

            llvm::SmallVector<llvm::Function *, 16> work;
            for (llvm::Function &f : m) {
                if (f.isDeclaration() || onlyAllocations.contains(&f) || s.lookup(f) || s.isAllocator(f))
                    continue;

                if (allocating.contains(&f) || (f.getInstructionCount() <= maxLinkerSize && linksHeap(f)))
                    work.push_back(&f);
            }

            for (llvm::Function *f : work) {
                llvm::SmallVector<llvm::CallBase *, 8> sites;
                bool recursive = false;
                for (llvm::User *u : f->users())
                    if (auto *cb = llvm::dyn_cast<llvm::CallBase>(u); cb && cb->getCalledFunction() == f) {
                        if (cb->getFunction() == f)
                            recursive = true;
                        sites.push_back(cb);
                    }

                if (recursive || sites.size() < 2 || sites.size() > maxSites)
                    continue;

                // the first call site keeps the original
                for (size_t k = 1; k < sites.size() && made < maxClones; k++) {
                    llvm::ValueToValueMapTy vmap;
                    llvm::Function *c = llvm::CloneFunction(f, vmap);
                    c->setName(getOriginalNameFromClone(*f) + ".clone" + llvm::Twine(++made));
                    c->setLinkage(llvm::GlobalValue::InternalLinkage);
                    sites[k]->setCalledFunction(c);
                }
            }
        }
        return made;
    }
}
