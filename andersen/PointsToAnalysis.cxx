#include "andersen/PointsToAnalysis.h"
#include "andersen/Andersen.h"
#include "andersen/NodeFactory.h"
#include "llvm/IR/GlobalValue.h"
#include "llvm/IR/GlobalVariable.h"
#include "llvm/IR/Instructions.h"

void PointsToAnalysis::run() {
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
        }

        PtsObj &obj = objs[it->second];
        uint64_t offset = obj.stride ? factory.getFieldOffset(n) % obj.stride : factory.getFieldOffset(n);

        auto [f, newLoc] = obj.fields.try_emplace(offset, uint32_t(locs.size()));
        if (newLoc) {
            locs.push_back({it->second, offset});
            _nodeOfLoc.push_back(n);
        }
        _locOfNode[n] = f->second;
    }

    for (auto &[cs, tgts] : _andersen->callTargets)
        if (uint32_t id = _program.getInstrId(cs); id != ~0u)
            callTgts[_program.getInstrId(cs)] = tgts;

    for (const Andersen::SpawnSite &s : _andersen->spawnSites) {
        SpawnInfo info{_program.getInstrId(s.cs), s.prim, s.data, s.routines};

        if (s.prim->event == Event::ONCE) {
            onceCalls.push_back(info);
        }
        else
            spawns.push_back(info);
    }

    escaped = _andersen->escapedFuncs;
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

const llvm::SparseBitVector<>& PointsToAnalysis::contentsOf(uint32_t locId) const {
    return translate(_andersen->getNodeFactory().getMergeTarget(_nodeOfLoc[locId]));
}

uint32_t PointsToAnalysis::findLoc(uint32_t objectId, uint64_t offset) const {
    const PtsObj &obj = objs[objectId];
    auto it = obj.fields.find(obj.stride ? offset % obj.stride : offset);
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
