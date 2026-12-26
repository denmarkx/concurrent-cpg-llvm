#include "analysis/SharedObjects.h"
#include "analysis/SyncModel.h"
#include "llvm/ADT/BitVector.h"
#include "llvm/IR/GlobalVariable.h"
#include <vector>

llvm::BitVector computeSharedObjects(const ProgramAnalysis &p, 
    const PointsToAnalysis &pta, const std::vector<SyncEvent> &events) {

    llvm::BitVector shared(pta.objs.size());
    std::vector<uint32_t> work;

    auto reach = [&](uint32_t loc) {
        uint32_t o = pta.locs[loc].objectId;
        if (!shared.test(o)) {
            shared.set(o);
            work.push_back(o);
        }
    };

    for (const SyncEvent &e : events) {
        if (e.kind != SyncKind::JOIN || !e.op)
            continue;
        auto *cb = llvm::cast<llvm::CallBase>(p.getInstructions()[e.instr]);
        if (const std::optional<ArgRef> &r = (*e.op)[Role::RETVAL_OUT]; r && r->index < cb->arg_size()) {
            for (uint32_t l : pta.ptsOf(cb->getArgOperand(r->index)))
                for (uint32_t m : pta.contentsOf(l))
                    reach(m);
        }
    }

    for (uint32_t o = 0; o < pta.objs.size(); o++) {
        ObjectKind k = pta.objs[o].kind;
        if (k == ObjectKind::GLOBAL) {
            if (auto *g = llvm::dyn_cast_or_null<llvm::GlobalVariable>(pta.objs[o].site);
                g && g->isThreadLocal())
                continue;
        }

        if (k == ObjectKind::GLOBAL || k == ObjectKind::UNIVERSAL) {
            shared.set(o);
            work.push_back(o);
        }
    }

    for (const SyncEvent &e : events) {
        if (e.kind != SyncKind::SPAWN)
            continue;

        auto *cb = llvm::cast<llvm::CallBase>(p.getInstructions()[e.instr]);
        if (const std::optional<ArgRef> &d = (*e.op)[Role::DATA]; d && d->index < cb->arg_size())
            for (uint32_t l : pta.ptsOf(cb->getArgOperand(d->index)))
                reach(l);

        // invoke spawns:
        if (const std::optional<ArgRef> &en = (*e.op)[Role::ENTRY]; en && en->invoke) {
            for (unsigned int a=en->index+1; a < cb->arg_size(); a++) {
                if (cb->getArgOperand(a)->getType()->isPointerTy())
                    for (uint32_t l : pta.ptsOf(cb->getArgOperand(a)))
                        reach(l);
            }
        }
    }

    while (!work.empty()) {
        uint32_t o = work.back();
        work.pop_back();

        for (const auto &[off, l] : pta.objs[o].fields) {
            for (uint32_t m : pta.contentsOf(l))
                reach(m);
        }
    }

    return shared;
}
