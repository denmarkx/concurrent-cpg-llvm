#include "MemoryModel.h"
#include "analysis/ThreadResolver.h"
#include "andersen/PointsToAnalysis.h"
#include "llvm/ADT/SparseBitVector.h"

MemoryModel::MemoryModel(const ProgramAnalysis &P, PointsToAnalysis &PTA, const ThreadResolver &TR, const OperationIndex &S) :
    _p(P), _pta(PTA), _tr(TR), _s(S) {}

void MemoryModel::run() {
    identifyEvents();
}

void MemoryModel::identifyEvents() {
    for (uint32_t i=0; i < _p.getInstructions().size(); i++) {
        const llvm::Instruction *instr = _p.getInstructions()[i];

        auto threads = _tr.getThreadsExecuting(i);
        if (threads.empty())
            continue;

        MemoryEvent event;
        event.instr = i;
        event.threads = threads;

        if (auto *load = llvm::dyn_cast<llvm::LoadInst>(instr)) {
            event.kind = EventKind::READ;
            event.rMode = load->getOrdering();
            event.locations = getAccessLocations(load->getPointerOperand(), load->getType());
        }

        else if(auto *store = llvm::dyn_cast<llvm::StoreInst>(instr)) {
            event.kind = EventKind::WRITE;
            event.wMode = store->getOrdering();
            event.locations = getAccessLocations(store->getPointerOperand(), store->getValueOperand()->getType());
        }
    }
}

/*
 * Returns locations of the object that reside in [offset, offset + size).
*/
llvm::SparseBitVector<> MemoryModel::getAccessLocations(const llvm::Value *ptr, llvm::Type *ty) const {
    uint64_t size = _p.m->getDataLayout().getTypeStoreSize(ty);

    llvm::SparseBitVector<> retval;
    for (uint32_t loc : _pta.ptsOf(ptr)) {
        const PtsObj &obj = _pta.objs[_pta.locs[loc].objectId];

        uint64_t low = _pta.locs[loc].offset;
        retval.set(low);

        for (auto it = obj.fields.lower_bound(low); it != obj.fields.end() && it->first < low + size; it++) {
            retval.set(it->second);
        }
    }

    return retval;
}