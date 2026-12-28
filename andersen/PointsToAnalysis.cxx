#include "andersen/PointsToAnalysis.h"
#include "andersen/Andersen.h"
#include "andersen/NodeFactory.h"
#include "llvm/ADT/SparseBitVector.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/DerivedTypes.h"
#include "llvm/IR/GlobalValue.h"
#include "llvm/IR/GlobalVariable.h"
#include "llvm/IR/InstrTypes.h"
#include "llvm/IR/Instructions.h"

static bool checkMerge(const llvm::Value *site, unsigned int stride) {
    if (stride == 0)
        return false;
    std::optional<uint64_t> size;
    if (auto *g = llvm::dyn_cast_or_null<llvm::GlobalVariable>(site))
        size = g->getParent()->getDataLayout().getTypeAllocSize(g->getValueType());
    else if (auto *a = llvm::dyn_cast_or_null<llvm::AllocaInst>(site))
        if (auto s = a->getAllocationSize(a->getModule()->getDataLayout()); s && !s->isScalable()) {
            size = s->getFixedValue();
        }
    return !size || *size > stride;
}

void PointsToAnalysis::run() {
    {
        auto &m = const_cast<llvm::Module&>(*_program.m);
        if (!m.getNamedGlobal(Andersen::CellName)) {
            auto *ptr = llvm::PointerType::getUnqual(m.getContext());
            new llvm::GlobalVariable(m, ptr, false, llvm::GlobalValue::InternalLinkage,
                llvm::ConstantPointerNull::get(ptr), Andersen::CellName);
        }
    }

    _andersen = std::make_unique<Andersen>(*_program.m, &_opIndex, true);

    const AndersNodeFactory &factory = _andersen->getNodeFactory();
    _locOfNode.assign(factory.getNumNodes(), ~0u);

    llvm::DenseMap<NodeIndex, uint32_t> objOfBase;
    for (NodeIndex n=0; n < factory.getNumNodes(); n++) {
        if (!factory.isObjectNode(n) || n == factory.getNullObjectNode())
            continue;

        NodeIndex base = factory.getRawFieldBase(n);
        auto [it, fresh] = objOfBase.try_emplace(base, uint32_t(objs.size()));
        if (fresh) {
            const llvm::Value *site = factory.getValueForNode(base);
            
            objs.push_back({kindOf(site, base), site});
            objs.back().stride = factory.getObjectStride(base);
            objs.back().base = base;
            objs.back().collapsed = checkMerge(site, objs.back().stride);
        }

        PtsObj &obj = objs[it->second];
        uint64_t offset = obj.stride ? factory.getFieldOffset(n) % obj.stride : factory.getFieldOffset(n);
        offset = factory.canonicalOffset(base, offset);

        auto [f, newLoc] = obj.fields.try_emplace(offset, uint32_t(locs.size()));
        if (newLoc) {
            locs.push_back({it->second, offset});
            _nodeOfLoc.push_back(n);
        }
        _locOfNode[n] = f->second;
    }

    for (auto &[cs, tgts] : _andersen->callTargets)
        if (uint32_t id = _program.getInstrId(cs); id != ~0u)
            callTgts[id] = tgts;

    for (const Andersen::SpawnSite &s : _andersen->spawnSites) {
        SpawnInfo info{_program.getInstrId(s.cs), s.prim, s.data, s.routines};

        if (s.prim->event == Event::ONCE) {
            onceCalls.push_back(info);
        } else if (s.prim->event == Event::CALLS) {
            callbacks.push_back(info);
        }
        else
            spawns.push_back(info);
    }

    for (auto &[cs, obj] : _andersen->handleObjs) {
        if (_locOfNode[obj] != ~0u)
            _handles[cs].set(_locOfNode[obj]);
    }

    escaped = _andersen->escapedFuncs;

    for (const llvm::CallBase *cs : _andersen->unknownCalls)
        if (uint32_t id = _program.getInstrId(cs); id != ~0u)
            unknownCalls.push_back(id);
}

const llvm::SparseBitVector<>& PointsToAnalysis::translate(NodeIndex rep) const {
    auto [it, fresh] = _cache.try_emplace(rep);
    if (fresh) {
        const auto &graph = _andersen->getPtsGraph();
        if (auto p = graph.find(rep); p != graph.end()) {
            for (NodeIndex e : p->second)
                if (_locOfNode[e] != ~0u)
                    it->second.set(_locOfNode[e]);
        }
    }
    return it->second;
}

const llvm::SparseBitVector<>& PointsToAnalysis::ptsOf(const llvm::Value *v) const {
    static const llvm::SparseBitVector<> e;
    
    const AndersNodeFactory &factory = _andersen->getNodeFactory();
    NodeIndex n = factory.lookupValueNode(v->stripPointerCasts());
    return n == AndersNodeFactory::InvalidIndex ? e : translate(factory.getMergeTarget(n));
}

const llvm::SparseBitVector<>& PointsToAnalysis::getHandleOf(const llvm::CallBase &cs) const {
    static const llvm::SparseBitVector<> e;
    auto it = _handles.find(&cs);
    return it == _handles.end() ? e : it->second;
}

const llvm::SparseBitVector<>& PointsToAnalysis::contentsOf(uint32_t locId) const {
    return translate(_andersen->getNodeFactory().getMergeTarget(_nodeOfLoc[locId]));
}

std::optional<std::pair<uint64_t, uint64_t>> PointsToAnalysis::arrayRange(uint32_t objId, uint64_t offset) const {
    return _andersen->getNodeFactory().smashedRange(objs[objId].base, offset);
}

uint32_t PointsToAnalysis::findLoc(uint32_t objectId, uint64_t offset) const {
    const PtsObj &obj = objs[objectId];
    uint64_t off = obj.stride ? offset % obj.stride : offset;
    auto it = obj.fields.find(_andersen->getNodeFactory().canonicalOffset(obj.base, off));
    return it == obj.fields.end() ? ~0u : it->second;
}

ObjectKind PointsToAnalysis::kindOf(const llvm::Value *site, NodeIndex base) const {
    const AndersNodeFactory &factory = _andersen->getNodeFactory();
    if (!site)
        return base == factory.getUniversalObjNode() ? ObjectKind::UNIVERSAL : ObjectKind::STATIC;
    
    if (auto *f = llvm::dyn_cast<llvm::Function>(site))
        return base == factory.getObjectNodeFor(f) ? ObjectKind::FUNC : ObjectKind::STATIC;

    if (llvm::isa<llvm::GlobalVariable>(site))
        return ObjectKind::GLOBAL;

    if (llvm::isa<llvm::AllocaInst>(site))
        return ObjectKind::STACK;

    return ObjectKind::HEAP;
}

std::string PointsToAnalysis::getObjectName(uint32_t objectId) const {
    const PtsObj &obj = objs[objectId];
    if (!obj.site)
        return obj.kind == ObjectKind::UNIVERSAL ? "<universal>" : "";

    std::string s;
    if (const auto *i = llvm::dyn_cast<llvm::Instruction>(obj.site)) {
        s = i->getFunction()->getName().str() + ":";
        if (i->hasName())
            s += "%" + i->getName().str();
        else if (const auto *cb = llvm::dyn_cast<llvm::CallBase>(i); cb && cb->getCalledFunction())
            s += "call " + cb->getCalledFunction()->getName().str();
        else
            s += i->getOpcodeName();
        return s;
    }
    return obj.site->getName().str();
}

uint32_t PointsToAnalysis::contentsKey(uint32_t locId) const {
    return _andersen->getNodeFactory().getMergeTarget(_nodeOfLoc[locId]);
}
