#include "HeapTypes.h"
#include "llvm/ADT/APInt.h"
#include "llvm/ADT/SmallPtrSet.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/DataLayout.h"
#include "llvm/IR/DerivedTypes.h"
#include "llvm/IR/GlobalVariable.h"
#include "llvm/IR/InstrTypes.h"
#include "llvm/IR/Instruction.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/Metadata.h"
#include "llvm/IR/Operator.h"
#include "llvm/IR/Type.h"
#include "llvm/IR/User.h"
#include "llvm/IR/Value.h"
#include "llvm/Support/Casting.h"

#include <set>

std::optional<std::array<uint64_t, 3>> HeapTypes::arrayIn(llvm::Type *t, uint64_t off, const llvm::DataLayout &dl) const {
    std::optional<std::array<uint64_t, 3>> found;
    uint64_t base = 0;

    for (unsigned depth = 0; t && depth < 16; depth++) {
        if (auto *st = dyn_cast<llvm::StructType>(t)) {
            if (st->isOpaque())
                break;

            const llvm::StructLayout *sl = dl.getStructLayout(st);
            if (off - base >= sl->getSizeInBytes())
                break;

            unsigned int i = sl->getElementContainingOffset(off - base);
            base += sl->getElementOffset(i);
            t = st->getElementType(i);

        } else if (auto *at = dyn_cast<llvm::ArrayType>(t)) {
            uint64_t elem = dl.getTypeAllocSize(at->getElementType());
            if (elem == 0 || off - base >= elem * at->getNumElements())
                break;

            found = std::array<uint64_t, 3>{base, base + elem * at->getNumElements(), elem};
            base += ((off - base) / elem) * elem;
            t = at->getElementType();

        } else {
            break;
        }
    }
    return found;
}

std::optional<std::array<uint64_t, 3>> HeapTypes::spanIn(const llvm::MDNode *n, uint64_t off) const {
    uint64_t base = 0;
    for (unsigned depth = 0; isStructNode(n) && depth < 16; depth++) {
        unsigned members = (n->getNumOperands() - 1) / 2;
        const llvm::MDNode *in = nullptr;
        uint64_t start = 0;
        uint64_t end = 0;

        for (unsigned i = 0; i < members; i++) {
            auto *c = llvm::mdconst::dyn_extract<llvm::ConstantInt>(n->getOperand(2 + 2 * i));
            if (!c)
                return std::nullopt;

            uint64_t offset = base + c->getZExtValue();
            if (offset > off)
                break;

            in = dyn_cast<llvm::MDNode>(n->getOperand(1 + 2 * i));
            start = offset;
            end = 0;
            for (unsigned j = i + 1; j < members; j++) {
                auto *d = llvm::mdconst::dyn_extract<llvm::ConstantInt>(n->getOperand(2 + 2 * j));
                if (d && base + d->getZExtValue() > offset) {
                    end = base + d->getZExtValue();
                    break;
                }
            }
        }

        if (!in || !end)
            return std::nullopt;

        if (isStructNode(in)) {
            n = in;
            base = start;
            continue;
        }

        uint64_t sz = scalarSize(in);
        if (sz && end - start > sz)
            return std::array<uint64_t, 3>{start, end, sz};
        return std::nullopt;
    }
    return std::nullopt;
}

bool HeapTypes::aggregateStartsWith(llvm::Type *outer, llvm::Type *inner) {
    for (llvm::Type *t = outer; t;) {
        if (t == inner)
            return true;
        if (auto *st = llvm::dyn_cast<llvm::StructType>(t))
            t = st->getNumElements() ? st->getElementType(0) : nullptr;
        else if (auto *at = llvm::dyn_cast<llvm::ArrayType>(t))
            t = at->getElementType();
        else
            return false;
    }
    return false;
}

const HeapLayout* HeapTypes::layoutOf(const llvm::Value *site) {
    auto [it, fresh] = _cache.try_emplace(site);
    if (!fresh)
        return it->second ? &*it->second : nullptr;

    std::set<llvm::StructType *> types;
    std::set<const llvm::MDNode*> tags;

    auto tag = [&](const llvm::Instruction *instr, int64_t offset) {
        const llvm::MDNode *t = instr->getMetadata(llvm::LLVMContext::MD_tbaa);
        if (!t || t->getNumOperands() < 3)
            return;

        auto *base = llvm::dyn_cast<llvm::MDNode>(t->getOperand(0));
        auto *o = llvm::mdconst::dyn_extract<llvm::ConstantInt>(t->getOperand(2));
        if (base && o && isStructNode(base) && int64_t(o->getZExtValue()) == offset)
            tags.insert(base);
    };

    llvm::SmallVector<std::pair<const llvm::Value *, int64_t>, 16> work{{site, 0}};
    llvm::SmallPtrSet<const llvm::Value *, 32> seen;

    // if this is buried deep in the call graph, then we'll only go up 32 levels and then stop
    // because otherwise we're just doing wpa inside wpa
    unsigned int calls = 0;

    while (!work.empty() && seen.size() < 256) {
        auto [p, off] = work.pop_back_val();
        if (!seen.insert(p).second)
            continue;

        for (const llvm::User *u : p->users()) {
            if (auto *c = dyn_cast<llvm::CastInst>(u)) {
                if (c->getType()->isPointerTy())
                    work.push_back({c, off});

            } else if (auto *g = dyn_cast<llvm::GEPOperator>(u)) {
                if (g->getPointerOperand() != p)
                    continue;
                auto *st = dyn_cast<llvm::StructType>(g->getSourceElementType());

                // c standrad still: with any idx the memory is an array of that struct
                if (st && !st->isOpaque() && g->getNumIndices() >= 2 && off == 0)
                    types.insert(st);

                llvm::APInt k(_dl.getIndexTypeSizeInBits(g->getType()), 0);
                if (g->accumulateConstantOffset(_dl, k))
                    work.push_back({g, off + k.getSExtValue()});

            } else if (auto *load = llvm::dyn_cast<llvm::LoadInst>(u)) {
                tag(load, off);

            } else if (auto *s = dyn_cast<llvm::StoreInst>(u)) {
                if (s->getPointerOperand() == p) {
                    tag(s, off);
                } else if (off == 0) {
                    // the pointer is kept in a slot: what is loaded from the slot is it
                    // try to figure out where we're loaded from. alloca, gvars, and loads are the best bet
                    const llvm::Value *slot = s->getPointerOperand()->stripPointerCasts();
                    if (isa<llvm::AllocaInst>(slot) || isa<llvm::GlobalVariable>(slot))
                        for (const llvm::User *su : slot->users())
                            if (auto *l = dyn_cast<llvm::LoadInst>(su); l && 
                                l->getPointerOperand() == slot && l->getType()->isPointerTy())
                                work.push_back({l, 0});
                }

            } else if (auto *cb = dyn_cast<llvm::CallBase>(u)) {
                const llvm::Function *f = cb->getCalledFunction();
                if (!f || f->isDeclaration() || off != 0 || ++calls > 32)
                    continue;
                for (unsigned a = 0; a < cb->arg_size() && a < f->arg_size(); a++)
                    if (cb->getArgOperand(a) == p)
                        work.push_back({f->getArg(a), 0});

            } else if (auto *r = dyn_cast<llvm::ReturnInst>(u); r && off == 0) {
                // alloc wrappers: where does the result go?
                const llvm::Function *f = r->getFunction();
                for (const llvm::User *fu : f->users())
                    if (auto *c = dyn_cast<llvm::CallBase>(fu); c && c->getCalledFunction() == f && ++calls <= 32)
                        work.push_back({c, 0});

            } else if (isa<llvm::PHINode>(u) || isa<llvm::SelectInst>(u)) {
                work.push_back({u, off});
            }
        }
    }

    for (const llvm::MDNode *t : tags) {
        if (llvm::StructType *st = llvm::StructType::getTypeByName(site->getContext(), ("struct" + nodeName(t).str())))
            types.insert(st);
    }

    for (bool changed = true; changed && types.size() > 1; ) {
        changed = false;
        for (llvm::StructType *a : types) {
            for (llvm::StructType *b : types)
                if (a != b && aggregateStartsWith(a, b)) {
                    types.erase(b);
                    changed = true;
                    break;
                }

            if (changed)
                break;
        }
    }

    HeapLayout l;
    if (types.size() == 1)
        l.type = *types.begin();

    else if (types.empty() && tags.size() == 1)
        l.tbaa = *tags.begin();

    if (!l.type && !l.tbaa)
        return nullptr;

    it = _cache.find(site);
    it->second = l;
    return &*it->second;
}

std::optional<std::array<uint64_t, 3>> HeapTypes::memberAt(const HeapLayout &l, uint64_t at) const {
    if (l.type)
        return arrayIn(l.type, at, _dl);
    if (l.tbaa)
        return spanIn(l.tbaa, at);
    return std::nullopt;
}
