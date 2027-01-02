#include "Ownership.h"
#include "program/OperationSummary.h"
#include "program/ProgramAnalysis.h"
#include "llvm/ADT/DenseMap.h"
#include "llvm/ADT/STLExtras.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/ADT/SparseBitVector.h"
#include "llvm/Analysis/ValueTracking.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/InstIterator.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/Operator.h"

bool Ownership::isOwned(uint32_t instr) const {
    return instr < _owned.size() && _owned.test(instr);
}

bool Ownership::isContainedIn(const llvm::Value *grp, const llvm::Value *outer) {
    llvm::SmallVector<const llvm::Value*, 8> work{grp};
    llvm::SmallPtrSet<const llvm::Value*, 8> seen;

    while (!work.empty()) {
        const llvm::Value *c = getGroupOf(work.pop_back_val());
        if (!seen.insert(c).second)
            continue;
        if (c == outer)
            return true;
        if (auto it = _containers.find(c); it != _containers.end())
            work.append(it->second.begin(), it->second.end());
    }

    return false;
}

bool Ownership::isOwnedAt(const llvm::Value *ptr, const llvm::Instruction *at) {
    const llvm::Value *root = getRootOf(ptr);
    if (!root || _root.lookup(root) != root)
        return false;

    if (auto *load = llvm::dyn_cast<llvm::LoadInst>(root)) {
        auto u = _unlink.find(load);
        if (u != _unlink.end() && u->second != at && 
            !_p.getDomTree(_p.getFuncId(at->getFunction())).dominates(u->second, at))
            return false;
    }

    llvm::SmallVector<const llvm::Instruction*, 8> published;
    llvm::SmallPtrSet<const llvm::Value*, 8> seen;
    getPublicationsOf(getGroupOf(root), published, seen);

    llvm::SmallPtrSet<const llvm::Instruction*, 8> block;
    getBlockersOf(root, block);

    for (const llvm::Instruction *instr : published) {
        if (instr == root || reaches(instr, at, block))
            return false;
    }

    return true;
}

void Ownership::run() {
    const auto &instrs = _p.getInstructions();
    _owned.resize(instrs.size());

    llvm::DenseSet<uint32_t> entries;
    for (const Thread &t : _tr.getAllThreads()) {
        entries.insert(t.entries.begin(), t.entries.end());
    }

    for (const FunctionInfo &fi : _p.getFunctions()) {
        const llvm::Function &f = *fi.f;
        if (f.isDeclaration())
            continue;
        if (f.getReturnType()->isPointerTy())
            _returning.insert(&f);

        bool direct = !f.hasAddressTaken() && !entries.contains(_p.getFuncId(&f)) && !f.use_empty();
        for (const llvm::Argument &arg : f.args()) {
            if (direct && arg.getType()->isPointerTy()) {
                _parameters.insert(&arg);
                _deepParams.insert(&arg);
            }
        }
    }

    // T: functions returning owned roots and params a function publishes
    //    lower lattice is owned or published
    // summaries only move one way: publishing and links grow, all the others don't..
    for (bool first = true;; first = false) {
        llvm::DenseSet<const llvm::Function *> returning;
        llvm::DenseSet<std::pair<const llvm::Function *, unsigned int>> publishing;
        llvm::DenseMap<const llvm::Argument*, bool> paramValid;
        llvm::DenseMap<const llvm::Argument*, bool> paramDeep;
        llvm::DenseMap<const llvm::Function*, unsigned int> newReturns;
        llvm::DenseMap<const llvm::Function*, unsigned int> newInner;
        llvm::DenseMap<const llvm::Function *, llvm::SmallVector<std::pair<unsigned, unsigned>, 2>> newLinks;

        for (const FunctionInfo &fi : _p.getFunctions()) {
            const llvm::Function &f = *fi.f;
            if (f.isDeclaration())
                continue;

            // published parameters
            llvm::SmallVector<const llvm::Argument*, 4> added;
            for (const llvm::Argument &arg : f.args()) {
                if (arg.getType()->isPointerTy() && _parameters.insert(&arg).second)
                    added.push_back(&arg);
            }
            analyzeFunction(f);

            for (const llvm::Argument &arg : f.args()) {
                if (!arg.getType()->isPointerTy())
                    continue;

                llvm::SmallVector<const llvm::Instruction*, 8> published;
                llvm::SmallPtrSet<const llvm::Value*, 8> seen;

                if (const llvm::Value *root = getRootOf(&arg)) {
                    getPublicationsOf(getGroupOf(root), published, seen);
                }

                if (!published.empty())
                    publishing.insert({&f, arg.getArgNo()});
            }

            // parameter -> parameter or into what it rets
            llvm::SmallVector<std::pair<unsigned int, unsigned int>, 2> links;
            for (const llvm::Argument &arg : f.args()) {
                if (!arg.getType()->isPointerTy())
                    continue;

                const llvm::Value *root = getRootOf(&arg);
                if (!root)
                    continue;

                // parameter -> parameter
                for (const llvm::Argument &argB : f.args()) {
                    if (&arg != &argB && argB.getType()->isPointerTy()) {
                        if (const llvm::Value *rootB = getRootOf(&argB); rootB &&
                                getGroupOf(root) != getGroupOf(rootB) &&
                                isContainedIn(getGroupOf(root), getGroupOf(rootB))) {
                            links.push_back({arg.getArgNo(), argB.getArgNo()});
                        }
                    }
                }

                // parameter -> ret
                for (const llvm::BasicBlock &bb : f) {
                    if (auto *ret = llvm::dyn_cast<llvm::ReturnInst>(bb.getTerminator()); ret 
                            && ret->getReturnValue() && ret->getReturnValue()->getType()->isPointerTy()) {

                        if (const llvm::Value *retRoot = getRootOf(ret->getReturnValue()); retRoot &&
                                getGroupOf(root) != getGroupOf(retRoot) &&
                                isContainedIn(getGroupOf(root), getGroupOf(retRoot))) {
                            links.push_back({arg.getArgNo(), ~0u});
                        }
                    }
                }
            }

            if (!links.empty())
                newLinks[&f] = std::move(links);

            // parameter may be returned?
            if (f.getReturnType()->isPointerTy()) {
                // first, regular params
                std::optional<unsigned int> idx;
                bool single = true;

                for (const llvm::BasicBlock &bb : f) {
                    if (auto *ret = llvm::dyn_cast<llvm::ReturnInst>(bb.getTerminator()); ret && ret->getReturnValue()) {
                        // get root of retval:
                        const llvm::Value *retRoot = getRootOf(ret->getReturnValue());
                        auto *arg = llvm::dyn_cast_or_null<llvm::Argument>(retRoot);
                        if (!arg || (idx && *idx != arg->getArgNo()))
                            single = false;
                        else
                            idx = arg->getArgNo();
                    }
                }

                if (single && idx)
                    newReturns[&f] = *idx;

                // then inner params:
                std::optional<unsigned int> innerIdx;
                bool singleInner = true;

                for (const llvm::BasicBlock &bb : f) {
                    if (auto *ret = llvm::dyn_cast<llvm::ReturnInst>(bb.getTerminator()); ret && ret->getReturnValue()) {
                        // get root of retval:
                        const llvm::Value *retRoot = getRootOf(ret->getReturnValue());
                        auto *arg = llvm::dyn_cast_or_null<llvm::Argument>(retRoot);
                        if (!arg || (idx && *idx != arg->getArgNo()))
                            singleInner = false;
                        else
                            innerIdx = arg->getArgNo();
                    }
                }

                if (singleInner && innerIdx && !(single && idx)) {
                    newInner[&f] = *innerIdx;
                }
            }

            for (const llvm::Argument *arg : added)
                _parameters.erase(arg);
            analyzeFunction(f);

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
                            !llvm::isa<llvm::AllocaInst>(r) &&
                            !_deep.count(r) &&
                            !_slotWrites.count(r) &&
                            !getInnerParameter(r) &&
                            isOwnedAt(v, ret);
                    }
                }

                if (any && all)
                    returning.insert(&f);
            }

            // traversing through the arguments at the calls that f makes
            bool runs = false;
            for (const Thread &t : _tr.getAllThreads()) {
                runs |= t.exec[_p.getFuncId(&f)] != Count::Zero;
            }

            if (runs) {
                for (const llvm::Instruction &i : llvm::instructions(f)) {
                    auto *cb = llvm::dyn_cast<llvm::CallBase>(&i);
                    const llvm::Function *c = cb ? cb->getCalledFunction() : nullptr;
                    if (!c || c->isDeclaration())
                        continue;

                    for (unsigned int k=0; k < cb->arg_size() && k < c->arg_size(); k++) {
                        const llvm::Argument *p = c->getArg(k);
                        if (!p->getType()->isPointerTy())
                            continue;

                        const llvm::Value *arg = cb->getArgOperand(k);
                        bool valid = llvm::isa<llvm::ConstantPointerNull>(arg->stripPointerCasts()) || isOwnedAt(arg, cb);

                        const llvm::Value *rt = valid ? getRootOf(arg) : nullptr;
                        bool deep = !rt || llvm::isa<llvm::AllocaInst>(rt) ||
                            (llvm::isa<llvm::Argument>(rt) && !_deepParams.contains(llvm::cast<llvm::Argument>(rt)));

                        auto [deepIt, deepFresh] = paramDeep.try_emplace(p, deep);
                        if (!deepFresh)
                            deepIt->second = deepIt->second && deep;

                        auto [it, fresh] = paramValid.try_emplace(p, valid);
                        if (!fresh)
                            it->second = it->second && valid;
                    }
                }
            }
        }

        llvm::DenseSet<const llvm::Argument*> owned;
        llvm::DenseSet<const llvm::Argument*> deepOwned;
        for (const llvm::Argument *p : _parameters) {
            if (paramValid.lookup(p)) {
                owned.insert(p);
                if (paramDeep.lookup(p) && _deepParams.contains(p))
                    deepOwned.insert(p);
            }
        }

        // keep everything published before:
        for (const auto &x : _publishing)
            publishing.insert(x);

        for (const auto &[f, l] : _links) {
            auto &to = newLinks[f];
            for (const auto &x : l) {
                if (!llvm::is_contained(to, x))
                    to.push_back(x);
            }
        }

        for (auto &[f, l]: newLinks) {
            llvm::sort(l);
        }

        // for decreasing, a summary is kept only if it holds unchanged
        auto keep = [&](llvm::DenseMap<const llvm::Function*, unsigned int> &cur,
            llvm::DenseMap<const llvm::Function*, unsigned int> &prev) {

            if (first)
                return; // but only after the first time

            llvm::SmallVector<const llvm::Function*, 8> drop;
            for (const auto &[f, k] : cur) {
                if (auto it = prev.find(f); it == prev.end() || it->second != k)
                    drop.push_back(f);
            }

            for (const llvm::Function *f : drop)
                cur.erase(f);
        };
        keep(newReturns, _returnsParam);
        keep(newInner, _returnsInside);

        bool stable = returning.size() == _returning.size()
            && publishing.size() == _publishing.size()
            && deepOwned.size() == _deepParams.size()
            && owned.size() == _parameters.size()
            && newReturns.size() == _returnsParam.size()
            && newInner.size() == _returnsInside.size()
            && newLinks.size() == _links.size();

        // llvm::errs() << "stable = " << stable << "\n";
        for (const auto &[f, l] : newLinks) {
            stable = stable && _links.count(f) && _links[f] == l;
        }
        // llvm::errs() << "stable after publishing check " << stable << "\n";

        _returning = std::move(returning);
        _publishing = std::move(publishing);
        _parameters = std::move(owned);
        _deepParams = std::move(deepOwned);
        _returnsParam = std::move(newReturns);
        _returnsInside = std::move(newInner);
        _links = std::move(newLinks);

        if (stable && !first)
            break;
    }

    const llvm::Function *prev = nullptr;
    for (const Access &acc : _ls.getAccesses().all()) {
        const llvm::Instruction *instr = instrs[acc.instr];
        if (instr->getFunction() != prev) {
            prev = instr->getFunction();
            analyzeFunction(*prev);
        }

        bool owned = false;
        if (const llvm::Value *ptr = llvm::getLoadStorePointerOperand(instr)) {
            owned = isOwnedAt(ptr, instr);
        } else if (auto *x = llvm::dyn_cast<llvm::AtomicCmpXchgInst>(instr)) {
            owned = isOwnedAt(x->getPointerOperand(), instr);
        } else if (auto *x = llvm::dyn_cast<llvm::AtomicRMWInst>(instr)) {
            owned = isOwnedAt(x->getPointerOperand(), instr);
        } else if (auto *cb = llvm::dyn_cast<llvm::CallBase>(instr); cb) {
            owned = true;
            bool any = false;

            for (unsigned int i=0; i < cb->arg_size(); i++) {
                if (cb->getArgOperand(i)->getType()->isPointerTy() && !cb->paramHasAttr(i, llvm::Attribute::StructRet)) {
                    any = true;
                    owned = owned && isOwnedAt(cb->getArgOperand(i), instr);
                }
                owned = owned && any;
            }
        }

        if (owned) {
            _owned.set(acc.instr);
        }
    }
}

/*
 * Computes root() for every ptr, groups, loaded contents, cell, container, stores, etc.
 *
 * roots are published by:
 * store root -> *q, where q without a root, then escapes into memory noone owns.
 * store root -> *q, q with root of another grp and not publication, q's grp contains root's grp.
 * call through ptr, anything can happen
 * call to a spawn op, handed to another thread
 * call to a defined func that publishes that param, _publishing
 * call to a function that links root into an arg or result without a root
 * ptrtoint; root as the stored value of only an rmw or cas
*/
void Ownership::analyzeFunction(const llvm::Function &f) {
    _root.clear();
    _published.clear();
    _parent.clear();
    _slotWrites.clear();
    _containers.clear();
    _merge.clear();
    _unlink.clear();
    _deep.clear();
    _cellStores.clear();
    _cellKey.clear();

    for (const llvm::Instruction &instr : llvm::instructions(f))
        if (instr.getType()->isPointerTy())
            getRootOf(&instr);

    for (const llvm::Argument &arg : f.args()) {
        if (arg.getType()->isPointerTy())
            getRootOf(&arg);
    }

    for (const auto &[a, b] : _merge) {
        const llvm::Value *aGrp = getGroupOf(a);
        const llvm::Value *bGrp = getGroupOf(b);
        if (aGrp != bGrp)
            _parent[aGrp] = bGrp;
    }

    populateCellStores(f);    

    // Object of each grp of roots. PTA is used here for things like std::ref
    llvm::DenseMap<const llvm::Value*, llvm::SparseBitVector<>> objs;
    for (const auto &[v, r] : _root) {
        if (r && r == v)
            objs[getGroupOf(r)] |= getObjectsOf(r);
    }

    for (const llvm::Instruction &i : llvm::instructions(f)) {
        if (auto *st = llvm::dyn_cast<llvm::StoreInst>(&i)) {
            const llvm::Value *val = st->getValueOperand();
            if (!val->getType()->isPointerTy())
                continue;

            const llvm::Value *root = getRootOf(val);
            const llvm::Value *in = getRootOf(st->getPointerOperand());
            llvm::SmallVector<const llvm::Value*, 4> roots;

            if (root)
                roots.push_back(root);
            else
                addAliased(val, objs, roots);

            for (const llvm::Value *rt : roots) {
                if (!in)
                    // stored into memory that nobody owns:
                    _published[getGroupOf(rt)].push_back(st);
                else if (getGroupOf(in) != getGroupOf(rt))
                    // container? but key is..what..
                    _containers[getGroupOf(rt)].push_back(in);
            }
        }

        else if (auto *cb = llvm::dyn_cast<llvm::CallBase>(&i)) {
            const llvm::Function *c = cb->getCalledFunction();
            const Operation *op = c ? _s.lookup(*c) : nullptr;

            if (c) {
                if (auto l = _links.find(c); l != _links.end()) {
                    for (auto &[k, j] : l->second) {
                        if (k >= cb->arg_size())
                            continue;

                        const llvm::Value *inner = getRootOf(cb->getArgOperand(k));
                        if (!inner)
                            continue;

                        const llvm::Value *outer = nullptr;
                        if (j == ~0u) {
                            outer = getRootOf(cb);
                        } else if (j < cb->arg_size()) {
                            outer = getRootOf(cb->getArgOperand(j));
                        }

                        if (!outer)
                            _published[getGroupOf(inner)].push_back(cb);
                        else if (getGroupOf(outer) != getGroupOf(inner))
                            _containers[getGroupOf(inner)].push_back(outer);
                    }
                }
            }

            for (unsigned int k=0; k < cb->arg_size(); k++) {
                const llvm::Value *arg = cb->getArgOperand(k);
                if (!arg->getType()->isPointerTy())
                    continue;

                const llvm::Value *root = getRootOf(arg);
                llvm::SmallVector<const llvm::Value*, 4> roots;
                if (root)
                    roots.push_back(root);
                else
                    addAliased(arg, objs, roots);

                if (roots.empty())
                    continue;

                bool publish = false;

                // call through tpr.
                if (!c)
                    publish = true;
                // call to a spawn op, handed to another thread
                else if (op)
                    publish = op->event == Event::THREAD_SPAWN;
                // lib call, no ptr kept
                else if (c->isDeclaration())
                    publish = false;
                else
                    publish = _publishing.contains({c, k});

                if (publish) {
                    for (const llvm::Value *rt : roots) {
                        _published[getGroupOf(rt)].push_back(cb);
                    }
                }
            }
        }

        else if (auto *pti = llvm::dyn_cast<llvm::PtrToIntInst>(&i)) {
            if (const llvm::Value *root = getRootOf(pti->getPointerOperand()))
                _published[getGroupOf(root)].push_back(&i);
        }

        else if (llvm::isa<llvm::AtomicCmpXchgInst>(&i) || llvm::isa<llvm::AtomicRMWInst>(&i)) {
            for (const llvm::Use &u : i.operands()) {
                if (u->getType()->isPointerTy() && u.getOperandNo() > 0) {
                    if (const llvm::Value *root = getRootOf(u.get())) {
                        _published[getGroupOf(root)].push_back(&i);
                    }
                }
            }
        }
    }
}

void Ownership::populateCellStores(const llvm::Function &f) {
    llvm::DenseMap<std::pair<const llvm::Value*, int64_t>, const llvm::Value *> firstAt;

    // contents of a cell are 1 grp, contained in the container's grp
    auto cellKeyOf = [&](const llvm::Value *ptr) -> std::pair<const llvm::Value*, int64_t> {
        auto c = cellOfAny(ptr);
        const llvm::Value *root = getRootOf(c.first);
        return {root ? getGroupOf(root) : nullptr, c.second};
    };

    for (const auto &[ld, c] : _deep) {
        auto *load = llvm::dyn_cast<llvm::LoadInst>(ld);
        if (!load) {
            _cellKey[ld] = {ld, 0};
            continue;
        }

        auto k = cellKeyOf(load->getPointerOperand());
        _cellKey[ld] = k;

        auto [it, fresh] = firstAt.try_emplace(k, ld);
        if (!fresh) {
            // in thi scase, we merge:
            const llvm::Value *a = ld;
            const llvm::Value *b = it->second;
            if (a != b)
                _parent[a] = b;
        }
    }

    // now populate containers with whats in deep
    for (const auto &[ld, c] : _deep) {
        _containers[getGroupOf(ld)].push_back(c);
    }

    // and cache the stores for the current func so that the store's ptr cell key knows about the actual store
    for (const llvm::Instruction &i : llvm::instructions(f)) {
        if (auto *st = llvm::dyn_cast<llvm::StoreInst>(&i)) {
            if (getRootOf(st->getPointerOperand())) {
                _cellStores[cellKeyOf(st->getPointerOperand())].push_back(st);
            }
        }
    }
}