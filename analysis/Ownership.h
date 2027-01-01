#pragma once

#include "analysis/Lockset.h"
#include "analysis/ThreadResolver.h"
#include "andersen/PointsToAnalysis.h"
#include "program/OperationSummary.h"
#include "program/ProgramAnalysis.h"
#include "llvm/ADT/BitVector.h"
#include "llvm/ADT/SparseBitVector.h"
#include "llvm/IR/Instructions.h"

/*
 * Adopts the general idea of Blackshear et al.'s ownership model.
*/
class Ownership {
#ifdef UNIT_TESTS
    friend class OwnershipTest;
#endif

public:
    Ownership(const ProgramAnalysis &P, const PointsToAnalysis &PTA,
        const Lockset &LS, const ThreadResolver &TR, const OperationIndex &S) :
    _p(P), _pta(PTA), _ls(LS), _tr(TR), _s(S) {}

    void run();
    bool isOwned(uint32_t instr) const;
    size_t count() const { return _owned.count(); }

private:
    void analyzeFunction(const llvm::Function &f);
    void populateCellStores(const llvm::Function &f);

    bool isOwnedAt(const llvm::Value *ptr, const llvm::Instruction *at);
    bool isContainedIn(const llvm::Value *grp, const llvm::Value *outer);

    const llvm::Value* getRootOf(const llvm::Value *v, unsigned int depth=0);
    const llvm::Value* getLocalSlot(const llvm::LoadInst &load, const llvm::Value *slot, unsigned int depth=0);
    const llvm::StoreInst* getUnlinkOf(const llvm::LoadInst &load);
    const llvm::Argument* getInnerParameter(const llvm::Value *root);

    std::pair<const llvm::Value*, int64_t> getCellOf(const llvm::Value *ptr);
    std::pair<const llvm::Value*, int64_t> cellOfAny(const llvm::Value *ptr);

    const llvm::Value* getGroupOf(const llvm::Value *root) const;
    const llvm::SparseBitVector<> getObjectsOf(const llvm::Value *v) const;

    void getPublicationsOf(const llvm::Value *v, llvm::SmallVectorImpl<const llvm::Instruction *> &out,
        llvm::SmallPtrSetImpl<const llvm::Value*> &seen) const;

    void getBlockersOf(const llvm::Value *v, llvm::SmallPtrSetImpl<const llvm::Instruction *> &out,
        unsigned int depth=0) const;

    bool reaches(const llvm::Instruction *from, const llvm::Instruction *to,
        const llvm::SmallPtrSetImpl<const llvm::Instruction *> &block) const;

    void addAliased(const llvm::Value *v, llvm::DenseMap<const llvm::Value*, llvm::SparseBitVector<>> &objs, llvm::SmallVectorImpl<const llvm::Value*> &out);

private:
    const ProgramAnalysis &_p;
    const PointsToAnalysis &_pta;
    const ThreadResolver &_tr;
    const Lockset &_ls;
    const OperationIndex &_s;

    llvm::DenseSet<const llvm::Function *> _returning;
    llvm::DenseSet<const llvm::Argument *> _parameters;
    llvm::DenseSet<const llvm::Argument *> _deepParams;

    llvm::DenseMap<const llvm::Function*, unsigned int> _returnsParam;
    llvm::DenseMap<const llvm::Function*, unsigned int> _returnsInside;

    llvm::DenseSet<std::pair<const llvm::Function *, unsigned int>> _publishing;

    llvm::DenseMap<const llvm::Value*, const llvm::Value*> _root;
    llvm::DenseMap<const llvm::Value*, const llvm::Value*> _parent;
    llvm::DenseMap<const llvm::Value*, const llvm::StoreInst*> _unlink;

    llvm::DenseMap<const llvm::Value*, llvm::SmallVector<const llvm::Instruction*, 4>> _published;
    llvm::DenseMap<const llvm::Value*, llvm::SmallVector<const llvm::Instruction*, 4>> _slotWrites;

    llvm::DenseMap<const llvm::Value*, llvm::SmallVector<const llvm::Value*, 2>> _containers;
    llvm::DenseMap<const llvm::Value*, const llvm::Value *> _deep;

    llvm::SmallVector<std::pair<const llvm::Value*, const llvm::Value*>, 16> _merge;

    llvm::DenseMap<const llvm::Value*, std::pair<const llvm::Value*, int64_t>> _cellKey;
    llvm::DenseMap<
        std::pair<const llvm::Value*, int64_t>,
        llvm::SmallVector<const llvm::StoreInst*, 2>> _cellStores;

    llvm::DenseMap<const llvm::Function*, llvm::SmallVector<
        std::pair<unsigned int, unsigned int>, 2>> _links;

    llvm::BitVector _owned;
};
