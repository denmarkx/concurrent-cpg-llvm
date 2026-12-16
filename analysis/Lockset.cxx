#include "Lockset.h"
#include "llvm/ADT/DenseSet.h"
#include "llvm/IR/DataLayout.h"
#include "llvm/IR/Instruction.h"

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
    const std::vector<SyncEvent> &events) :
    _p(P),
    _pta(PTA),
    _tr(TR),
    _events(events)
{}

void Lockset::run() {
    buildAccesses();
}

void Lockset::buildAccesses() {
    const llvm::DataLayout &layout = _p.m->getDataLayout();
    for (uint32_t i=0; i < _p.getInstructions().size(); i++) {
        const llvm::Instruction *instr = _p.getInstructions()[i];
        const llvm::Value *ptr = llvm::getLoadStorePointerOperand(instr);

        if (_tr.getThreadsExecuting(i).empty()) {
            llvm::errs() << "empty for " << *instr << "\n";
            continue;
        }

        llvm::Type *ty = nullptr;
        Access access{};
        access.instr = i;

        if (auto *load = llvm::dyn_cast<llvm::LoadInst>(instr)) {
            ty = load->getType();
            access.atomic = load->isAtomic();
        }

        else if(auto *store = llvm::dyn_cast<llvm::StoreInst>(instr)) {
            ty = store->getValueOperand()->getType();
            access.isWrite = true;
            access.atomic = store->isAtomic();
        } else continue;

        access.locations = _pta.ptsOf(ptr);
        access.size = layout.getTypeStoreSize(ty);
        _acc.add(std::move(access), _pta);
    }
}

const Accesses& Lockset::getAccesses() const {
    return _acc;
}
