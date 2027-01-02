#include "Ownership.h"
#include "analysis/HeapContextClone.h"
#include "andersen/PointsToAnalysis.h"
#include "llvm/ADT/APInt.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/ADT/SparseBitVector.h"
#include "llvm/Analysis/ValueTracking.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/DataLayout.h"
#include "llvm/IR/Dominators.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/InstrTypes.h"
#include "llvm/IR/Instruction.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/User.h"

/*
 * Base Ptr and constant offset
*/
std::pair<const llvm::Value*, int64_t> Ownership::getCellOf(const llvm::Value *ptr) {
    const llvm::DataLayout &layout = _p.m->getDataLayout();
    llvm::APInt offset(layout.getIndexTypeSizeInBits(ptr->getType()), 0);
    const llvm::Value *base = ptr->stripAndAccumulateConstantOffsets(layout, offset, true);
    return {base, offset.getSExtValue()};
}

std::pair<const llvm::Value*, int64_t> Ownership::cellOfAny(const llvm::Value *ptr) {
    if (llvm::isa<Instruction>(ptr))
        return getCellOf(ptr);
    return {ptr->stripPointerCasts(), 0};
}

/*
 * Returns a load from a local slot (merge of values stored to the cell)
*/
const llvm::Value* Ownership::getLocalSlot(const llvm::LoadInst &load, 
        const llvm::Value *slot, unsigned int depth) {

    if (!llvm::isa<llvm::AllocaInst>(slot))
        return nullptr;

    auto cell = cellOfAny(load.getPointerOperand());

    llvm::SmallVector<const llvm::Value*, 8> work;
    llvm::SmallVector<const llvm::Value*, 8> stored;
    llvm::SmallPtrSet<const llvm::Value*, 8> seen;
    work.push_back(slot);

    while (!work.empty()) {
        const llvm::Value *v = work.pop_back_val();
        if (!seen.insert(v).second)
            continue;

        for (const llvm::User *u : v->users()) {
            if (llvm::isa<llvm::LoadInst>(u))
                continue;

            if (auto *store = llvm::dyn_cast<llvm::StoreInst>(u)) {
                if (store->getValueOperand() == v)
                    return nullptr;

                if (cellOfAny(store->getPointerOperand()) == cell) {
                    stored.push_back(store->getValueOperand());
                    _slotWrites[&load].push_back(store);
                }
                continue;
            }

            if (llvm::isa<llvm::GetElementPtrInst>(u) || llvm::isa<llvm::CastInst>(u)) {
                work.push_back(u);
                continue;
            }

            if (auto *intrinsic = llvm::dyn_cast<llvm::IntrinsicInst>(u); intrinsic &&
                    intrinsic->isLifetimeStartOrEnd())
                continue;

            if (llvm::isa<llvm::DbgInfoIntrinsic>(u))
                continue;

            return nullptr;
        }
    }

    _root[&load] = &load;
    for (const llvm::Value *x : stored) {
        if (!x->getType()->isPointerTy())
            return nullptr;

        if (llvm::isa<llvm::ConstantPointerNull>(x->stripPointerCasts()))
            continue;

        const llvm::Value *root = getRootOf(x, depth+1);
        if (!root)
            return nullptr;
        _merge.push_back({&load, root});
    }

    return stored.empty() ? nullptr : &load;
}

const llvm::Value* Ownership::getRootOf(const llvm::Value *v, unsigned int depth) {
    v = v->stripPointerCasts();

    const llvm::Value *root = nullptr;
    if (auto *gep = llvm::dyn_cast<llvm::GEPOperator>(v)) {
        root = getRootOf(gep->getPointerOperand(), depth+1);
    } else if (llvm::isa<llvm::AllocaInst>(v)) {
        root = v;
    } else if (auto *a = llvm::dyn_cast<llvm::Argument>(v)) {
        root = _parameters.contains(a) ? a : nullptr;
    } else if (auto *cb = llvm::dyn_cast<llvm::CallBase>(v)) {
        const llvm::Function *func = cb->getCalledFunction();

        auto same = func ? _returnsParam.find(func) : _returnsParam.end();
        auto inner = func ? _returnsInside.find(func) : _returnsInside.end();

        if (same != _returnsParam.end() && same->second < cb->arg_size()) {
            root = getRootOf(cb->getArgOperand(same->second), depth+1);
        } else if (inner != _returnsInside.end() && inner->second < cb->arg_size()) {
            if (const llvm::Value *in = getRootOf(cb->getArgOperand(inner->second), depth+1)) {
                _deep[cb] = in;
                root = cb;
            }
        } else {
            root = nullptr;
            if (func && (HeapContext::isLibcAllocator(func->getName()) || _returning.contains(func)))
                root = cb;
        }

    } else if (auto *load = llvm::dyn_cast<llvm::LoadInst>(v)) {
        const llvm::Value *obj = llvm::getUnderlyingObject(load->getPointerOperand());

        if (const llvm::StoreInst *store = getUnlinkOf(*load)) {
            _unlink[load] = store;
            root = load;
        } else if (llvm::isa<llvm::AllocaInst>(obj) || 
                (llvm::isa<llvm::Argument>(obj) && llvm::cast<llvm::Argument>(obj)->hasByValAttr())) {
            root = getLocalSlot(*load, obj, depth);
        } else {
            // what an owned obj pts to is owned with it
            // so a load from owned mem becomes a root even though its contained in a container's root
            // so we'll keep those in _deep
            const llvm::Value *c = getRootOf(load->getPointerOperand(), depth+1);
            if (auto *arg = llvm::dyn_cast_or_null<llvm::Argument>(c); arg && !_deepParams.contains(arg)) {
                c = nullptr;
            }

            if (c && llvm::isa<llvm::AllocaInst>(c)) {
                c = nullptr;
            }

            if (c) {
                _deep[load] = c;
                root = load;
            }
        }

    } else if (llvm::isa<llvm::PHINode>(v) || llvm::isa<llvm::SelectInst>(v)) {
        _root[v] = v;
        llvm::SmallVector<const llvm::Value*, 4> in;

        if (auto *phi = llvm::dyn_cast<llvm::PHINode>(v))
            in.append(phi->incoming_values().begin(), phi->incoming_values().end());
        else
            in = {
                llvm::cast<llvm::SelectInst>(v)->getTrueValue(),
                llvm::cast<llvm::SelectInst>(v)->getFalseValue(),
            };

        bool all = true;
        for (const llvm::Value *x : in) {
            if (llvm::isa<llvm::ConstantPointerNull>(x->stripPointerCasts()))
                continue;

            const llvm::Value *rt = getRootOf(x, depth+1);
            if (!rt) {
                all = false;
                break;
            }
            _merge.push_back({v, rt});
        }
        root = all ? v : nullptr;
    }

    _root[v] = root;
    return root;
}

const llvm::Value* Ownership::getGroupOf(const llvm::Value *root) const {
    while (true) {
        auto it = _parent.find(root);
        if (it == _parent.end() || it->second == root)
            return root;
        root = it->second;
    }
}

const llvm::SparseBitVector<> Ownership::getObjectsOf(const llvm::Value *v) const {
    llvm::SparseBitVector<> out;
    for (uint32_t l : _pta.ptsOf(v)) {
        if (_pta.objs[_pta.locs[l].objectId].kind != ObjectKind::UNIVERSAL)
            out.set(_pta.locs[l].objectId);
    }
    return out;
}

void Ownership::addAliased(const llvm::Value *v, llvm::DenseMap<const llvm::Value*, llvm::SparseBitVector<>> &objs, llvm::SmallVectorImpl<const llvm::Value*> &out) {
    llvm::SparseBitVector<> o = getObjectsOf(v);
    if (o.empty())
        return;

    for (const auto &[grp, os] : objs) {
        if (os.intersects(o))
            out.push_back(grp);
    }
}

/*
 * Populates out (and seen) of where instances of a group of roots are published.
*/
void Ownership::getPublicationsOf(const llvm::Value *v, llvm::SmallVectorImpl<const llvm::Instruction *> &out,
    llvm::SmallPtrSetImpl<const llvm::Value*> &seen) const {

    if (!seen.insert(v).second)
        return;

    if (auto it = _published.find(v); it != _published.end()) {
        out.append(it->second.begin(), it->second.end());
    }

    if (auto it = _containers.find(v); it != _containers.end()) {
        for (const llvm::Value *c : it->second) {
            getPublicationsOf(getGroupOf(c), out, seen);
        }
    }
}

/*
 * Only gets the instructions that make a root's next instance
 * in the case of a cell (list->other), we also get the stores to that cell
 * which should already be cached at this point for the current function.
*/
void Ownership::getBlockersOf(const llvm::Value *v, llvm::SmallPtrSetImpl<const llvm::Instruction *> &out) const {
    // walking up containers is acyclic, while is fine here.
    llvm::SmallPtrSet<const llvm::Value*, 8> seen;

    while (seen.insert(v).second) {
        auto d = _deep.find(v);
        if (d == _deep.end())
            break;

        auto cell = _cellKey.lookup(v);
        for (const llvm::StoreInst *st : _cellStores.lookup(cell)) {
            out.insert(st);
        }
        v = d->second;
    }

    if (auto wrt = _slotWrites.find(v); wrt != _slotWrites.end()) {
        out.insert(wrt->second.begin(), wrt->second.end());
        return;
    }

    if (auto *instr = llvm::dyn_cast<llvm::Instruction>(v))
        out.insert(instr);
}

/*
 * T if from reaches to on a path that passes none of the blockers.
*/
bool Ownership::reaches(const llvm::Instruction *from, const llvm::Instruction *to,
        const llvm::SmallPtrSetImpl<const llvm::Instruction *> &block) const {
    
    auto check = [&](const llvm::BasicBlock *bb, const llvm::Instruction *start, const llvm::Instruction *end) {
        bool on = (start == nullptr);
        for (const llvm::Instruction &i : *bb) {
            if (&i == end)
                return false;
            if (on && block.contains(&i))
                return true;
            if (&i == start)
                on = true;
        }
        return false;
    };

    const llvm::BasicBlock *fb = from->getParent();
    const llvm::BasicBlock *tb = to->getParent();

    if (fb == tb && from->comesBefore(to))
        return !check(fb, from, to);

    if (check(fb, from, nullptr))
        return false;

    llvm::SmallPtrSet<const llvm::BasicBlock*, 32> seen;
    llvm::SmallVector<const llvm::BasicBlock*, 32> work;
    work.insert(work.end(), llvm::succ_begin(fb), llvm::succ_end(fb));

    while (!work.empty()) {
        const llvm::BasicBlock *bb = work.pop_back_val();
        if (!seen.insert(bb).second)
            continue;
        if (bb == tb && !check(bb, nullptr, to))
            return true;
        if (check(bb, nullptr, nullptr))
            continue;
        work.append(llvm::succ_begin(bb), llvm::succ_end(bb));
    }

    return false;
}

/*
 * Returns the store that unlinks wha ta load under a lock took from its cell.
*/
const llvm::StoreInst* Ownership::getUnlinkOf(const llvm::LoadInst &load) {
    if (!load.getType()->isPointerTy())
        return nullptr;

    uint32_t instr = _p.getInstrId(&load);
    const llvm::SparseBitVector<> &held = _ls.getMayAt(instr);
    if (held.empty())
        return nullptr;

    auto cell = cellOfAny(load.getPointerOperand());
    const llvm::Function *f = load.getFunction();
    const llvm::DominatorTree &dt = _p.getDomTree(_p.getFuncId(f));

    for (const llvm::Instruction &i : llvm::instructions(*f)) {
        if (auto *store = llvm::dyn_cast<llvm::StoreInst>(&i)) {
            if (store->getValueOperand()->getType()->isPointerTy()
                && cellOfAny(store->getPointerOperand()) == cell
                && dt.dominates(&load, store)
                && _ls.getMayAt(_p.getInstrId(store)).intersects(held)) {
                return store;
            }
        }
    }

    return nullptr;
}

const llvm::Argument* Ownership::getInnerParameter(const llvm::Value *root) {
    // chain -> container ->, this is acyclic
    llvm::SmallPtrSet<const llvm::Value*, 8> seen;
    while (seen.insert(root).second) {
        auto d = _deep.find(root);
        if (d == _deep.end())
            return nullptr;

        root = d->second;

        if (auto *arg = llvm::dyn_cast<llvm::Argument>(root))
            return arg;
    }

    return nullptr;
}