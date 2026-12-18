/*
 * These are sort of just utils related to constants and initializers..
 * but I don't really have a good place to put it.
*/

#include "andersen/PointsToAnalysis.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/DataLayout.h"
#include "llvm/IR/GlobalVariable.h"
#include <optional>

namespace Util {

    inline std::optional<int64_t> getScalarAt(const llvm::Constant *c, uint64_t offset, const llvm::DataLayout& layout) {
        if (!c || llvm::isa<UndefValue>(c))
            return std::nullopt;

        if (c->isNullValue())
            return 0;

        if (auto *ci = llvm::dyn_cast<llvm::ConstantInt>(c)) {
            return offset == 0 && ci->getBitWidth() <= 64 ?
                std::optional<int64_t>(ci->getZExtValue()) :
                std::nullopt;
        }

        llvm::Type *ty = c->getType();
        if (auto *st = llvm::dyn_cast<llvm::StructType>(ty)) {
            const llvm::StructLayout *sl = layout.getStructLayout(st);

            if (offset >= sl->getSizeInBytes().getFixedValue())
                return std::nullopt;

            unsigned k = sl->getElementContainingOffset(offset);
            return getScalarAt(
                c->getAggregateElement(k),
                offset - sl->getElementOffset(k).getFixedValue(), layout
            );
        }

        llvm::Type *et = nullptr;
        if (auto *at = llvm::dyn_cast<llvm::ArrayType>(ty))
            et = at->getElementType();
        else if (auto *vt = llvm::dyn_cast<llvm::FixedVectorType>(ty))
            et = vt->getElementType();

        if (!et)
            return std::nullopt;

        uint64_t es = layout.getTypeAllocSize(et).getFixedValue();
        if (es == 0)
            return std::nullopt;

        uint64_t k = offset / es;
        return getScalarAt(c->getAggregateElement(unsigned(k)), offset - k * es, layout);
    }

    inline std::optional<int64_t> getInitializerValue(const PointsToAnalysis &pta, uint32_t location) {
        const PtsObj &obj = pta.objs[pta.locs[location].objectId];
        if (obj.kind != ObjectKind::GLOBAL)
            return std::nullopt;

        auto *gv = llvm::dyn_cast<llvm::GlobalVariable>(obj.site);
        if (!gv || !gv->hasDefinitiveInitializer())
            return std::nullopt; // probably extern or weak?

        return getScalarAt(gv->getInitializer(), pta.locs[location].offset, gv->getParent()->getDataLayout());
    }

    static const llvm::Value *stripFlagCasts(const llvm::Value *v) {
        for (;;) {
            if (auto *c = llvm::dyn_cast<llvm::CastInst>(v);
                c && (llvm::isa<llvm::ZExtInst>(c) || llvm::isa<llvm::SExtInst>(c) || llvm::isa<llvm::TruncInst>(c))) {
                v = c->getOperand(0);
                continue;
            }
            if (auto *b = llvm::dyn_cast<llvm::BinaryOperator>(v);
                b && b->getOpcode() == llvm::Instruction::And && llvm::isa<llvm::ConstantInt>(b->getOperand(1))) {
                v = b->getOperand(0);
                continue;
            }
            return v;
        }
    }
};
