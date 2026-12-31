#pragma once

#include "analysis/Lockset.h"
#include "analysis/ThreadResolver.h"
#include "andersen/PointsToAnalysis.h"
#include "program/OperationSummary.h"
#include "program/ProgramAnalysis.h"
#include "llvm/ADT/BitVector.h"

/*
 * Adopts the general idea of Blackshear et al.'s ownership model.
*/
class Ownership {
public:
    Ownership(const ProgramAnalysis &P, const PointsToAnalysis &PTA,
        const Lockset &LS, const ThreadResolver &TR, const OperationIndex &S) :
    _p(P), _pta(PTA), _ls(LS), _tr(TR), _s(S) {}

    void run();
    bool isOwned(uint32_t instr) const;
    size_t count() const { return _owned.count(); }

private:
    void analyzeFunction(const llvm::Function &f);
    bool isOwnedAt(const llvm::Value *ptr, const llvm::Instruction *at);

    const llvm::Value* getRootOf(const llvm::Value *v, unsigned int depth=0);

private:
    const ProgramAnalysis &_p;
    const PointsToAnalysis &_pta;
    const ThreadResolver &_tr;
    const Lockset &_ls;
    const OperationIndex &_s;

    llvm::DenseSet<const llvm::Function *> _returning;
    llvm::DenseSet<std::pair<const llvm::Function *, unsigned int>> _publishing;

    llvm::BitVector _owned;
};