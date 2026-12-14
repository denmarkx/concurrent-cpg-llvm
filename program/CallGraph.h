#pragma once

#include "llvm/ADT/ArrayRef.h"
#include "llvm/ADT/BitVector.h"
#include "llvm/ADT/DenseMap.h"
#include "llvm/ADT/SmallVector.h"

#include <vector>

struct CallEdge {
  uint32_t caller, callee;
  uint32_t site;
  bool viaPrimitive;
};

class CallGraph {
public:
  explicit CallGraph(uint32_t numFuncs) : out(numFuncs), in(numFuncs) {}

  void addEdge(uint32_t caller, uint32_t callee, uint32_t site, bool viaPrimitive);
  void finish();

  llvm::BitVector closure(llvm::ArrayRef<uint32_t> roots) const;

public:
  llvm::ArrayRef<CallEdge> edgesAt(uint32_t site) const {
    auto it = atSite.find(site);
    if (it == atSite.end()) return {};
    return it->second;
  }

  llvm::ArrayRef<CallEdge> edgesFrom(uint32_t f) const {
    return out[f];
  }

  llvm::ArrayRef<CallEdge> edgesInto(uint32_t f) const {
    return in[f];
  }

  llvm::ArrayRef<std::vector<uint32_t>> sccsCallersFirst() const {
    return sccs;
  }

  uint32_t sccOf(uint32_t f) const {
    return sccIndex[f]; 
  }

  bool isRecursive(uint32_t f) const {
    return recursive[f];
  }

private:
  void tarjan();

private:
  std::vector<std::vector<CallEdge>> out, in;
  std::vector<std::vector<uint32_t>> sccs;
  std::vector<uint32_t> sccIndex;
  llvm::BitVector recursive;

  llvm::DenseMap<uint32_t, llvm::SmallVector<CallEdge, 1>> atSite;
};
