#define DEBUG_TYPE "andersen"

#include "Andersen.h"
#include "NodeFactory.h"

#include "llvm/Support/Debug.h"
#include "llvm/IR/Module.h"

#include <unordered_set>
#include <optional>
#include <queue>

using namespace llvm;

Andersen::Andersen(const Module &module, bool solveConstraints) { runOnModule(module, solveConstraints); }
Andersen::Andersen(const Module &module, const OperationIndex *primitives, bool solveConstraints) {
    _primitives = primitives;
    runOnModule(module, solveConstraints);
}

/*
 * Fills in the transitive pointsTo set for a given context.
 * This differs from getPointsToSet in the fact that the context is not the default context ID.
*/
void Andersen::fillPointsToSet(const llvm::Value* v, PtsSetType &ptsSet) {
    if (!v->getType()->isPointerTy()) return;
    
    NodeIndex vIdx = nodeFactory.getValueNodeFor(v);
    assert(vIdx != AndersNodeFactory::InvalidIndex);

    NodeIndex ptrTgt = nodeFactory.getMergeTarget(vIdx);
    assert(ptrTgt != AndersNodeFactory::InvalidIndex);

    std::unordered_set<NodeIndex> visited;
    std::queue<NodeIndex> worklist;

    auto ptsItr = ptsGraph.find(ptrTgt);
    if (ptsItr == ptsGraph.end()) return;
    
    for (auto vx : ptsItr->second) {
        if (vx == nodeFactory.getNullObjectNode()) continue;
        if (visited.insert(vx).second)
            worklist.push(vx);
    }

    while (!worklist.empty()) {
        unsigned int c = worklist.front();
        worklist.pop();

        if (c == nodeFactory.getUniversalObjNode() ||
            c == nodeFactory.getNullObjectNode())
            continue;

        const llvm::Value *cv = nodeFactory.getValueForNode(c);
        if (!cv) continue;

        if (std::find(ptsSet.begin(), ptsSet.end(), cv) == ptsSet.end())
            ptsSet.push_back(cv);

        auto ptsItr2 = ptsGraph.find(c);
        if (ptsItr2 == ptsGraph.end()) continue;
        for (auto vx : ptsItr2->second) {
            if (vx == nodeFactory.getNullObjectNode() ||
                vx == nodeFactory.getUniversalObjNode())
                continue;
            if (visited.insert(vx).second)
                worklist.push(vx);
        }
    }
}

void Andersen::getPointsToSet(const llvm::Value *v, PtsSetType &ptsSet) {
    if (v)
        fillPointsToSet(v, ptsSet);
}