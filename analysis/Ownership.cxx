#include "Ownership.h"
#include "program/ProgramAnalysis.h"
#include "llvm/Analysis/ValueTracking.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/Operator.h"

bool Ownership::isOwned(uint32_t instr) const {
    return instr < _owned.size() && _owned.test(instr);
}

bool Ownership::isOwnedAt(const llvm::Value *ptr, const llvm::Instruction *at) {
    return true;
}

const llvm::Value* Ownership::getRootOf(const llvm::Value *v, unsigned int depth) {
    v = v->stripPointerCasts();

    const llvm::Value *root = nullptr;
    if (auto *gep = llvm::dyn_cast<llvm::GEPOperator>(v)) {
        root = getRootOf(gep->getPointerOperand(), depth+1);
    } else if (llvm::isa<llvm::AllocaInst>(v)) {
        root = v;
    } else if (auto *a = llvm::dyn_cast<llvm::Argument>(v)) {
        // TODO
    } else if (auto *cb = llvm::dyn_cast<llvm::CallBase>(v)) {
        // TODO
    } else if (auto *load = llvm::dyn_cast<llvm::LoadInst>(v)) {
        const llvm::Value *obj = llvm::getUnderlyingObject(load->getPointerOperand());
        // TODO: check if byval then check if local slot (need to review llvm hsemantics here)
    } else if (llvm::isa<llvm::PHINode>(v) || llvm::isa<llvm::SelectInst>(v)) {
        // TODO: resolve loop back edge..
    }
    return root;
}

void Ownership::run() {
    const auto &instrs = _p.getInstructions();
    _owned.resize(instrs.size());

    for (const FunctionInfo &fi : _p.getFunctions()) {
        const llvm::Function &f = *fi.f;
        if (f.isDeclaration())
            continue;
        if (f.getReturnType()->isPointerTy())
            _returning.insert(&f);
    }

    // T: functions returning owned roots and params a function publishes
    //    lower lattice is owned or published
    // TODO: i cannot exactly think of a good loop condition for this FP right now
    for (unsigned int i=0; i < 20; i++) {
        llvm::DenseSet<const llvm::Function *> returning;
        llvm::DenseSet<std::pair<const llvm::Function *, unsigned int>> publishing;

        for (const FunctionInfo &fi : _p.getFunctions()) {
            const llvm::Function &f = *fi.f;
            if (f.isDeclaration())
                continue;

            // published parameters
            // TODO:

            // returns:
            if (_returning.contains(&f)) {
                bool all = true;
                bool any = false;

                for (const llvm::BasicBlock &bb : f) {
                    if (auto *ret = llvm::dyn_cast<llvm::ReturnInst>(bb.getTerminator());
                            ret && ret->getReturnValue()) {
                        const llvm::Value *v = ret->getReturnValue();

                        if (llvm::isa<llvm::ConstantPointerNull>(v->stripPointerCasts()))
                            continue;

                        const llvm::Value *r = getRootOf(v);
                        any = true;
                        all = all && r &&
                            !llvm::isa<llvm::Argument>(r) &&
                            !llvm::isa<llvm::AllocaInst>(r);

                        if (any && all)
                            returning.insert(&f);
                    }
                }
            }
        }
    }
}
