#include "Andersen.h"
#include "CycleDetector.h"
#include "NodeFactory.h"
#include "PtsSet.h"
#include "SparseBitVectorGraph.h"
#include "Constraint.h"

#include "llvm/ADT/DenseMap.h"
#include "llvm/ADT/DenseSet.h"
#include "llvm/ADT/STLFunctionalExtras.h"
#include "llvm/IR/GlobalValue.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/Module.h"

#include <cstdlib>
#include <numeric>
#include <optional>
#include <queue>

using namespace llvm;

bool EnableHCD = true;
bool EnableLCD = true;

static constexpr unsigned MaxFieldsPerObject = 256;

namespace {

struct ConstraintEdge {
  NodeIndex dst;
  int64_t offset = 0;
  unsigned stride = 0;
};

// This class represent the constraint graph
class ConstraintGraphNode {
private:
  NodeIndex idx;

  using CopyNodeSet = llvm::SmallVector<NodeIndex, 4>;
  using NodeSet = llvm::SmallVector<ConstraintEdge, 4>;

  CopyNodeSet copyEdges;
  NodeSet loadEdges;
  NodeSet storeEdges;
  NodeSet gepEdges;

  static bool insertEdge(NodeSet &vec, NodeIndex dst, int64_t offset = 0, unsigned stride = 0) {
    auto it = llvm::find_if(vec, [&](const ConstraintEdge& e) {
      return e.dst == dst && e.offset == offset && e.stride == stride;
    });
    if (it != vec.end())
      return false;
    vec.push_back({dst, offset, stride});
    return true;
  }

  static bool removeEdge(NodeSet &vec, NodeIndex dst) {
    auto it = llvm::find_if(vec, [&dst](const ConstraintEdge& e) { return e.dst == dst; });
    if (it == vec.end())
      return false;

    *it = vec.back();
    vec.pop_back();
    return true;
  }

  bool insertCopyEdge(NodeIndex dst) {
    if (llvm::is_contained(copyEdges, dst))
      return false;
    copyEdges.push_back(dst);
    return true;
  }

  bool removeCopyEdge(NodeIndex dst) {
    auto it = llvm::find(copyEdges, dst);
    if (it == copyEdges.end())
      return false;

    *it = copyEdges.back();
    copyEdges.pop_back();
    return true;
  }

  bool replaceEdge(NodeSet &vec, NodeIndex oldIdx, NodeIndex newIdx) {
    bool changed = false;
    for (auto &e : vec) {
      if (e.dst == oldIdx) {
        e.dst = newIdx;
        changed = true;
      }
    }
    return changed;
  }

  bool insertLoadEdge(NodeIndex dst) { return insertEdge(loadEdges, dst); }
  bool removeLoadEdge(NodeIndex dst) { return removeEdge(loadEdges, dst); }

  bool insertStoreEdge(NodeIndex dst) { return insertEdge(storeEdges, dst); }
  bool removeStoreEdge(NodeIndex dst) { return removeEdge(storeEdges, dst); }

  bool insertGepEdge(NodeIndex dst, int64_t offset, unsigned stride) {
    return insertEdge(gepEdges, dst, offset, stride);
  }

  bool isEmpty() const {
    return copyEdges.empty() && loadEdges.empty() && storeEdges.empty() && gepEdges.empty();
  }

  void mergeEdges(const ConstraintGraphNode &other) {
    for (auto e : other.copyEdges)
      insertCopyEdge(e);

    for (auto e : other.loadEdges)
      insertLoadEdge(e.dst);

    for (auto e : other.storeEdges)
      insertStoreEdge(e.dst);

    for (auto e : other.gepEdges)
      insertGepEdge(e.dst, e.offset, e.stride);
  }

  ConstraintGraphNode(NodeIndex i) : idx(i) {
    copyEdges.reserve(4);
    loadEdges.reserve(2);
    storeEdges.reserve(2);
  }

public:
  using iterator = NodeSet::iterator;
  using const_iterator = NodeSet::const_iterator;

  using copy_iterator = CopyNodeSet::iterator;
  using const_copy_iterator = CopyNodeSet::const_iterator;

  NodeIndex getNodeIndex() const { return idx; }

  bool replaceCopyEdge(NodeIndex oldIdx, NodeIndex newIdx) {
    return removeCopyEdge(oldIdx) && insertCopyEdge(newIdx);
  }

  bool replaceLoadEdge(NodeIndex oldIdx, NodeIndex newIdx) { return replaceEdge(loadEdges, oldIdx, newIdx ); }
  bool replaceStoreEdge(NodeIndex oldIdx, NodeIndex newIdx) { return replaceEdge(storeEdges, oldIdx, newIdx ); }
  bool replaceGEPEdge(NodeIndex oldIdx, NodeIndex newIdx) { return replaceEdge(gepEdges, oldIdx, newIdx ); }

  copy_iterator begin() { return copyEdges.begin(); }
  copy_iterator end() { return copyEdges.end(); }

  const_copy_iterator begin() const { return copyEdges.begin(); }
  const_copy_iterator end() const { return copyEdges.end(); }

  const NodeSet& loads() const { return loadEdges; }
  const NodeSet& stores() const { return storeEdges; }
  const NodeSet& geps() const { return gepEdges; }
  const CopyNodeSet& copies() const { return copyEdges; }

  friend class ConstraintGraph;
};

class ConstraintGraph {
private:
  typedef llvm::DenseMap<NodeIndex, ConstraintGraphNode> NodeMapTy;
  NodeMapTy graph;

public:
  typedef NodeMapTy::iterator iterator;
  typedef NodeMapTy::const_iterator const_iterator;

  ConstraintGraph() {
    graph.reserve(1 << 17);
  }

  bool insertCopyEdge(NodeIndex src, NodeIndex dst) {
    return getOrInsertNode(src)->insertCopyEdge(dst);
  }

  bool insertLoadEdge(NodeIndex src, NodeIndex dst) {
    return getOrInsertNode(src)->insertLoadEdge(dst);
  }

  bool insertStoreEdge(NodeIndex dst, NodeIndex src) {
    return getOrInsertNode(dst)->insertStoreEdge(src);
  }

  bool insertGepEdge(NodeIndex src, NodeIndex dst, int64_t offset, unsigned stride) {
    return getOrInsertNode(src)->insertGepEdge(dst, offset, stride);
  }

  void mergeNodes(NodeIndex dst, NodeIndex src) {
    auto itr = graph.find(src);
    if (itr == graph.end())
      return;
    ConstraintGraphNode srcNode = itr->second;
    getOrInsertNode(dst)->mergeEdges(srcNode);
  }

  void deleteNode(NodeIndex idx) { graph.erase(idx); }

  ConstraintGraphNode *getNodeWithIndex(NodeIndex idx) {
    auto itr = graph.find(idx);
    if (itr == graph.end())
      return nullptr;
    else
      return &(itr->second);
  }

  ConstraintGraphNode *getOrInsertNode(NodeIndex idx) {
    auto itr = graph.find(idx);
    if (itr == graph.end())
      itr = graph.insert(std::make_pair(idx, ConstraintGraphNode(idx))).first;
    return &(itr->second);
  }

  iterator begin() { return graph.begin(); }
  iterator end() { return graph.end(); }
  const_iterator begin() const { return graph.begin(); }
  const_iterator end() const { return graph.end(); }
};

} // namespace

// Specialize the AnderGraphTraits for ConstraintGraph
template <> class AndersGraphTraits<ConstraintGraph> {
public:
  typedef ConstraintGraphNode NodeType;
  typedef MapValueIterator<ConstraintGraph::const_iterator> NodeIterator;
  typedef ConstraintGraphNode::const_copy_iterator ChildIterator;

  static inline ChildIterator child_begin(const NodeType *n) {
    return n->begin();
  }
  static inline ChildIterator child_end(const NodeType *n) { return n->end(); }

  static inline NodeIterator node_begin(const ConstraintGraph *g) {
    return NodeIterator(g->begin());
  }
  static inline NodeIterator node_end(const ConstraintGraph *g) {
    return NodeIterator(g->end());
  }
};

namespace {

// The worklist for our analysis
class AndersWorkList {
private:
  // The FIFO queue
  std::queue<NodeIndex> list;
  // Avoid duplicate entries in FIFO queue
  llvm::DenseSet<NodeIndex> set;

public:
  AndersWorkList() {}
  void enqueue(NodeIndex elem) {
    if (!set.count(elem)) {
      list.push(elem);
      set.insert(elem);
    }
  }
  NodeIndex dequeue() {
    assert(!list.empty() && "Trying to dequeue an empty queue!");
    NodeIndex ret = list.front();
    list.pop();
    set.erase(ret);
    return ret;
  }
  bool isEmpty() const { return list.empty(); }
};

// The technique used here is described in "The Ant and the Grasshopper: Fast
// and Accurate Pointer Analysis for Millions of Lines of Code. In Programming
// Language Design and Implementation (PLDI), June 2007." It is known as the
// "HCD" (Hybrid Cycle Detection) algorithm. It is called a hybrid because it
// performs an offline analysis and uses its results during the solving (online)
// phase. This is just the offline portion
class OfflineCycleDetector : public CycleDetector<SparseBitVectorGraph> {
private:
  // The node factory
  AndersNodeFactory &nodeFactory;

  // The offline constraint graph
  SparseBitVectorGraph offlineGraph;
  DenseMap<NodeIndex, NodeIndex> collapseMap;
  DenseMap<NodeIndex, NodeIndex> mergeMap;
  SparseBitVector<> scc;
  NodeIndex numNodes;

  // Return the node index of the "ref node" (used to represent *n) of n.
  // We won't actually create that ref node. We cannot use the NodeIndex of that
  // refNode to index into nodeFactory
  NodeIndex getRefNodeIndex(NodeIndex n) const {
    return n + numNodes;
  }

  void buildOfflineConstraintGraph(
      const std::vector<AndersConstraint> &constraints) {
    for (auto const &c : constraints) {
      NodeIndex srcTgt = nodeFactory.getMergeTarget(c.getSrc());
      NodeIndex dstTgt = nodeFactory.getMergeTarget(c.getDest());
      switch (c.getType()) {
      case AndersConstraint::ADDR_OF:
        break;
      case AndersConstraint::LOAD: {
        offlineGraph.insertEdge(getRefNodeIndex(srcTgt), dstTgt);
        break;
      }
      case AndersConstraint::STORE: {
        offlineGraph.insertEdge(srcTgt, getRefNodeIndex(dstTgt));
        break;
      }
      case AndersConstraint::COPY: {
        offlineGraph.insertEdge(srcTgt, dstTgt);
        break;
      }
      case AndersConstraint::GEP: {
        offlineGraph.insertEdge(srcTgt, dstTgt);
        break;
      }
      }
    }
  }

  NodeType *getRep(NodeIndex idx) override {
    return offlineGraph.getOrInsertNode(idx);
  }

  // Specify how to process the non-rep nodes if a cycle is found
  void processNodeOnCycle(NodeIndex node, NodeIndex repNode) override {
    scc.set(node);
  }

  // Specify how to process the rep nodes if a cycle is found
  void processCycleRepNode(NodeIndex node) override {
    // A trivial cycle is not interesting
    if (scc.count() == 0)
      return;

    scc.set(node);

    // The representative is the first non-ref node
    NodeIndex repNode = scc.find_first();
    assert(repNode < numNodes && "The SCC didn't have a non-Ref node!");
    for (auto itr = ++scc.begin(), ite = scc.end(); itr != ite; ++itr) {
      NodeIndex cycleNode = *itr;
      if (cycleNode >= numNodes)
        // For REF nodes, insert it to the collapse map
        collapseMap[cycleNode - numNodes] = repNode;
      else
        // For VAR nodes, insert it to the merge map
        // We don't merge the nodes immediately to avoid affecting the DFS
        mergeMap[cycleNode] = repNode;
    }

    scc.clear();
  }

public:
  OfflineCycleDetector(const std::vector<AndersConstraint> &cs,
                       AndersNodeFactory &n)
      : nodeFactory(n), numNodes(n.getNumNodes()) {
    // Build the offline constraint graph first before we move on
    buildOfflineConstraintGraph(cs);
  }

  void run() override {
    runOnGraph(&offlineGraph);

    // Merge the nodes in mergeMap
    for (auto const &mapping : mergeMap)
      nodeFactory.mergeNode(mapping.second, mapping.first);

    // We don't need these structures any more. The only thing we keep should be
    // those info that are necessary to answer collapsing target queries
    mergeMap.clear();
    offlineGraph.releaseMemory();
    releaseSCCMemory();
  }

  // Return InvalidIndex if no collapse target found
  NodeIndex getCollapseTarget(NodeIndex n) {
    auto itr = collapseMap.find(n);
    if (itr == collapseMap.end())
      return AndersNodeFactory::InvalidIndex;
    else
      return itr->second;
  }
};

void buildConstraintGraph(ConstraintGraph &cGraph,
                          const std::vector<AndersConstraint> &constraints,
                          AndersNodeFactory &nodeFactory,
                          llvm::DenseMap<NodeIndex, AndersPtsSet> &ptsGraph) {
  for (auto const &c : constraints) {
    NodeIndex srcTgt = nodeFactory.getMergeTarget(c.getSrc());
    NodeIndex dstTgt = nodeFactory.getMergeTarget(c.getDest());
    switch (c.getType()) {
    case AndersConstraint::ADDR_OF: {
      // We don't want to replace src with srcTgt because, after all, the
      // address of a variable is NOT the same as the address of another
      // variable
      ptsGraph[dstTgt].insert(c.getSrc());
      break;
    }
    case AndersConstraint::LOAD: {
      cGraph.insertLoadEdge(srcTgt, dstTgt);
      break;
    }
    case AndersConstraint::STORE: {
      cGraph.insertStoreEdge(dstTgt, srcTgt);
      break;
    }
    case AndersConstraint::COPY: {
      cGraph.insertCopyEdge(srcTgt, dstTgt);
      break;
    }
    case AndersConstraint::GEP: {
      cGraph.insertGepEdge(srcTgt, dstTgt, c.getOffset(), c.getStride());
      break;
    }
    }
  }
}

class OnlineCycleDetector : public CycleDetector<ConstraintGraph> {
private:
  AndersNodeFactory &nodeFactory;
  ConstraintGraph &constraintGraph;
  llvm::function_ref<void(NodeIndex, NodeIndex)> collapse;
  const DenseSet<NodeIndex> &candidates;

  NodeType *getRep(NodeIndex idx) override {
    return constraintGraph.getOrInsertNode(nodeFactory.getMergeTarget(idx));
  }
  // Specify how to process the non-rep nodes if a cycle is found
  void processNodeOnCycle(NodeIndex node, NodeIndex repNode) override {
    collapse(nodeFactory.getMergeTarget(repNode), nodeFactory.getMergeTarget(node));
  }

  // Specify how to process the rep nodes if a cycle is found
  void processCycleRepNode(NodeIndex node) override {}

public:
  OnlineCycleDetector(AndersNodeFactory &n, ConstraintGraph &co,
                      llvm::function_ref<void(NodeIndex, NodeIndex)> c,
                      const DenseSet<NodeIndex> &ca)
      : nodeFactory(n), constraintGraph(co), collapse(c), candidates(ca) {}

  void run() override {
    // Perform cycle detection on for nodes on the candidate list
    for (auto node : candidates)
      runOnNode(node);
  }
};

} // end of anonymous namespace

struct Andersen::SolverState {
  ConstraintGraph constraintGraph;
  DenseMap<NodeIndex, AndersPtsSet> deltaPts;
  AndersWorkList workList1, workList2;
  AndersWorkList *currWorkList = &workList1, *nextWorkList = &workList2;
  size_t flushed = 0;
  DenseSet<NodeIndex> resend;
};

static inline uint64_t encodeEdge(NodeIndex a, NodeIndex b) {
    return (uint64_t(a) << 32) | b;
}

static inline NodeIndex decodeSrc(uint64_t e) {
  return NodeIndex(e >> 32);
}

static inline NodeIndex decodeDst(uint64_t e) {
  return NodeIndex(e & 0xffffffff);
}

static void pruneEdges(
  DenseSet<uint64_t> &edges,
  AndersNodeFactory &factory) {

  DenseSet<uint64_t> valid;
  valid.reserve(edges.size());

  for (uint64_t e : edges) {
    NodeIndex src = decodeSrc(e);
    NodeIndex dst = decodeDst(e);

    if (factory.getMergeTarget(src) == src &&
        factory.getMergeTarget(dst) == dst) {
      valid.insert(e);
    }
  }

  edges = std::move(valid);
}

void Andersen::collapseNodes(NodeIndex dst, NodeIndex src) {
  if (dst == src)
    return;
  SolverState &s = *_solver;

  // Node merge
  nodeFactory.mergeNode(dst, src);
  auto ptsItr = ptsGraph.find(src);
  if (ptsItr != ptsGraph.end()) {
    AndersPtsSet moved = std::move(ptsItr->second);
    ptsGraph.erase(ptsItr);
    ptsGraph[dst].unionWith(moved);
  }
  s.deltaPts.erase(src);
  s.constraintGraph.mergeNodes(dst, src);
  s.constraintGraph.deleteNode(src);

  auto defItr = _deferredCalls.find(src);
  if (defItr != _deferredCalls.end()) {
    auto moved = std::move(defItr->second);
    _deferredCalls.erase(defItr);
    _deferredCalls[dst].append(moved.begin(), moved.end());
  }
  s.resend.insert(dst);
}

void Andersen::flushResends() {
  SolverState &s = *_solver;
  DenseSet<NodeIndex> nodes = std::move(s.resend);
  s.resend.clear();
  for (NodeIndex n : nodes) {
    NodeIndex rep = nodeFactory.getMergeTarget(n);
    auto ptsItr = ptsGraph.find(rep);
    if (ptsItr == ptsGraph.end() || ptsItr->second.isEmpty())
      continue;
    s.deltaPts[rep].unionWith(ptsItr->second);
    s.nextWorkList->enqueue(rep);
  }
}

// pts(to) |= pts(from)
void Andersen::propagate(NodeIndex from, NodeIndex to) {
  SolverState &s = *_solver;
  AndersPtsSet &toPts = ptsGraph[to];
  auto fromItr = ptsGraph.find(from);
  if (fromItr == ptsGraph.end() || fromItr->second.isEmpty())
    return;
  AndersPtsSet newPts;
  if (fromItr->second.subtract(toPts, newPts)) {
    toPts.unionWith(newPts);
    s.deltaPts[to].unionWith(newPts);
    s.nextWorkList->enqueue(to);
  }
}

bool Andersen::gepLeavesObject(NodeIndex obj, int64_t offset) const {
  NodeIndex base = nodeFactory.getRawFieldBase(obj);
  int64_t off = int64_t(nodeFactory.getFieldOffset(obj)) + offset;

  if (nodeFactory.getFieldOffsets(base).size() >= MaxFieldsPerObject)
    return true;

  const Value *v = nodeFactory.getValueForNode(base);

  std::optional<uint64_t> size;

  if (const AllocaInst *alloca = dyn_cast_or_null<AllocaInst>(v)) {
    if (auto s = alloca->getAllocationSize(*_layout); s && !s->isScalable())
      size = s->getFixedValue();
  } else if (const GlobalVariable *gv = dyn_cast_or_null<GlobalVariable>(v)) {
    size = _layout->getTypeAllocSize(gv->getValueType()).getFixedValue();
  }

  return size && *size > 0 && off >= int64_t(*size);
}

NodeIndex Andersen::fieldObjectAt(NodeIndex obj, int64_t offset, unsigned stride) {
  unsigned before = nodeFactory.getNumNodes();
  unsigned needStride = 0;

  // a global or stack slot step inside an array member of a typed object,
  // we sort of smash the elements into one location (assuming other circumstances hold of course)
  //
  // in this case, we assume a step from the array is taken to stay in it and one oob, like -1,
  // will be the ptr before the array
  if ((stride || offset < 0) && _layout) {
    NodeIndex base = nodeFactory.getRawFieldBase(obj);
    uint64_t from = nodeFactory.getFieldOffset(obj);
    int64_t off = int64_t(from) + offset;

    // the array the step starts in whose elements are the step's size
    std::optional<std::array<uint64_t, 3>> arr;
    if (stride && off >= 0)
      arr = arrayMember(base, uint64_t(off), stride);

    if (!arr)
      arr = arrayMember(base, uint64_t(off));

    if (!arr && stride && off >= 0)
      arr = arrayMember(base, uint64_t(off));

    if (arr) {
      uint64_t move = stride ? stride : uint64_t(-offset);
      smashArray(base, *arr, move);

      int64_t step = int64_t(std::gcd(move, (*arr)[2]));
      int64_t rel = off - int64_t((*arr)[0]);
      return fieldObjectAt(base, int64_t((*arr)[0]) + ((rel % step) + step) % step, 0);
    }
  }

  NodeIndex fieldObj = nodeFactory.getFieldObjectAt(obj, offset, stride, needStride);
  if (needStride) {
    setObjectStride(obj, needStride);
    fieldObj = nodeFactory.getFieldObjectAt(obj, offset, stride, needStride);
    assert(!needStride && "Stride did not settle");
  }

  if (fieldObj >= before)
    replayMemcpyIfNew(fieldObj);
  return fieldObj;
}

void Andersen::setObjectStride(NodeIndex obj, unsigned stride) {
  NodeIndex base = nodeFactory.getRawFieldBase(obj);
  nodeFactory.setObjectStride(base, stride);
  SmallVector<uint64_t, 8> offsets(nodeFactory.getFieldOffsets(base));

  for (uint64_t off : offsets) {
    if (off < stride)
      continue;
    NodeIndex from = nodeFactory.getFieldObjectIfExists(base, off);
    NodeIndex into = fieldObjectAt(base, int64_t(off % stride), 0);
    collapseNodes(nodeFactory.getMergeTarget(into), nodeFactory.getMergeTarget(from));
  }

  flushResends();
}

void Andersen::addDeferredCall(NodeIndex n, DeferredCall d) {
  NodeIndex rep = nodeFactory.getMergeTarget(n);
  _deferredCalls[rep].push_back(d);
  if (_solver)
    _deferredAdded.push_back({rep, d});
}

static bool checkCallType(const CallBase &cs, const Function &f) {
  FunctionType *ct = cs.getFunctionType();
  FunctionType *ft = f.getFunctionType();
  if (ft->isVarArg() ? ct->getNumParams() < ft->getNumParams() : ct->getNumParams() != ft->getNumParams())
    return false;
  for (unsigned int i=0; i < ft->getNumParams(); i++) {
    if (ct->getParamType(i)->isPointerTy() != ft->getParamType(i)->isPointerTy())
      return false;
  }
  return ct->getReturnType()->isVoidTy() || !ft->getReturnType()->isVoidTy();
}

void Andersen::fireDeferredCall(const DeferredCall &d, NodeIndex v) {
  const Function *f = dyn_cast_or_null<Function>(nodeFactory.getValueForNode(v));
  bool isCode = f && v == nodeFactory.getObjectNodeFor(f);
  switch (d.kind) {
  case DeferredCall::Indirect: 
    if (isCode && checkCallType(*d.cs, *f))
      addConstraintForCallee(d.cs, f);
    break;
  case DeferredCall::Escaped:
    if (isCode)
      bindEscapedFunction(f);
    break;
  case DeferredCall::Spawn:
    if (isCode)
      bindSpawnRoutine(d.idx, f);
    break;
  case DeferredCall::Memcpy:
    copyMemcpyContents(d.idx, v, d.isSource);
    break;
  }
}

// Insert the constraints added since the last flush into the graph, and send
// each new edge what its source already holds. Fire deferred calls added since
// the last flush on their node's current set. Repeat until neither grows.
void Andersen::flushNewConstraints() {
  SolverState &s = *_solver;
  while (s.flushed < constraints.size() || !_deferredAdded.empty()) {
    for (; s.flushed < constraints.size(); ++s.flushed) {
      const AndersConstraint c = constraints[s.flushed];
      NodeIndex srcTgt = nodeFactory.getMergeTarget(c.getSrc());
      NodeIndex dstTgt = nodeFactory.getMergeTarget(c.getDest());
      NodeIndex from = srcTgt;
      switch (c.getType()) {
      case AndersConstraint::ADDR_OF:
        if (ptsGraph[dstTgt].insert(c.getSrc())) {
          s.deltaPts[dstTgt].insert(c.getSrc());
          s.nextWorkList->enqueue(dstTgt);
        }
        continue;
      case AndersConstraint::COPY:
        if (srcTgt != dstTgt && s.constraintGraph.insertCopyEdge(srcTgt, dstTgt))
          propagate(srcTgt, dstTgt);
        continue;
      case AndersConstraint::LOAD:
        s.constraintGraph.insertLoadEdge(srcTgt, dstTgt);
        break;
      case AndersConstraint::STORE:
        s.constraintGraph.insertStoreEdge(dstTgt, srcTgt);
        from = dstTgt;
        break;
      case AndersConstraint::GEP:
        s.constraintGraph.insertGepEdge(srcTgt, dstTgt, c.getOffset(), c.getStride());
        break;
      }

      auto ptsItr = ptsGraph.find(from);
      if (ptsItr != ptsGraph.end() && !ptsItr->second.isEmpty()) {
        s.deltaPts[from].unionWith(ptsItr->second);
        s.nextWorkList->enqueue(from);
      }
    }

    auto added = std::move(_deferredAdded);
    _deferredAdded.clear();
    for (auto &[n, d] : added) {
      auto ptsItr = ptsGraph.find(nodeFactory.getMergeTarget(n));
      if (ptsItr == ptsGraph.end())
        continue;
      AndersPtsSet current = ptsItr->second;
      for (NodeIndex v : current)
        fireDeferredCall(d, v);
    }
  }
}

void Andersen::bindEscapedFunction(const Function *f) {
  if (f->isDeclaration() || isInterior(f) || !escapedFuncs.insert(f))
    return;

  NodeIndex univIndex = nodeFactory.getUniversalPtrNode();
  for (const Argument &arg : f->args()) {
    NodeIndex argIndex = nodeFactory.getValueNodeFor(&arg);
    if (argIndex != AndersNodeFactory::InvalidIndex)
      addConstraint(AndersConstraint::COPY, argIndex, univIndex);
  }

  NodeIndex retIndex = nodeFactory.getReturnNodeFor(f);
  if (retIndex != AndersNodeFactory::InvalidIndex)
    addConstraint(AndersConstraint::COPY, univIndex, retIndex);

  NodeIndex vaIndex = nodeFactory.getVarargNodeFor(f);
  if (vaIndex != AndersNodeFactory::InvalidIndex)
    constraints.emplace_back(AndersConstraint::COPY, vaIndex, univIndex);
}

void Andersen::copyMemcpyContents(unsigned idx, NodeIndex v, bool isSource) {
  MemcpySite &site = _memcpySites[idx];
  auto &mine = isSource ? site.srcObjs : site.dstObjs;
  if (llvm::is_contained(mine, v))
    return;

  mine.push_back(v);
  SmallVector<NodeIndex, 2> others = isSource ? site.dstObjs : site.srcObjs;

  const auto fieldless = [&](NodeIndex n) {
    if (n == nodeFactory.getUniversalObjNode())
      return true;
    const Value *val = nodeFactory.getValueForNode(n);
    return val && isa<Function>(val);
  };

  const auto strideOne = [&](NodeIndex base) {
    if (nodeFactory.getObjectStride(base) != 1)
      setObjectStride(base, 1);
  };

  for (NodeIndex other : others) {
    NodeIndex src = isSource ? v : other;
    NodeIndex dst = isSource ? other : v;
  
    if (src == nodeFactory.getNullObjectNode() || dst == nodeFactory.getNullObjectNode())
      continue;

    NodeIndex sBase = nodeFactory.getRawFieldBase(src), dBase = nodeFactory.getRawFieldBase(dst);
    if (isReadOnlyObject(dst))
      continue;

    // a constant src copied into a universal has every field flow out and the src keeps fields
    if (fieldless(dst) && !fieldless(src) && isReadOnlyObject(src)) {
      SmallVector<uint64_t, 8> offsets(nodeFactory.getFieldOffsets(sBase));
      offsets.push_back(0);

      for (uint64_t k : offsets) {
        constraints.emplace_back(AndersConstraint::COPY, dst, fieldObjectAt(sBase, int64_t(k), 0));
      }

      _memcpyPairs[sBase].push_back({0, dst, std::nullopt});
      continue;
    }

    if (fieldless(src) || fieldless(dst)) {
      if (!fieldless(src)) strideOne(sBase);
      if (!fieldless(dst)) strideOne(dBase);
      constraints.emplace_back(AndersConstraint::COPY,
        fieldless(dst) ? dst : dBase,
        fieldless(src) ? src : sBase);
      continue;
    }

    if (!site.len) {
      strideOne(sBase);
      strideOne(dBase);
    }

    uint64_t sOff = nodeFactory.getFieldOffset(src), dOff = nodeFactory.getFieldOffset(dst);
    SmallVector<uint64_t, 8> offsets(nodeFactory.getFieldOffsets(sBase));
    offsets.push_back(0);

    for (uint64_t k : offsets) {
      if (unsigned st = nodeFactory.getObjectStride(sBase))
        k %= st;
      if (k < sOff || (site.len && k >= sOff + *site.len))
        continue;
      NodeIndex from = fieldObjectAt(sBase, int64_t(k), 0);
      NodeIndex to = fieldObjectAt(dBase, int64_t(dOff + (k - sOff)), 0);
      constraints.emplace_back(AndersConstraint::COPY, to, from);
    }
    _memcpyPairs[sBase].push_back({sOff, dst, site.len});
  }
}

void Andersen::replayMemcpyIfNew(NodeIndex fieldObj) {
  NodeIndex base = nodeFactory.getRawFieldBase(fieldObj);
  uint64_t k = nodeFactory.getFieldOffset(fieldObj);
  auto itr = _memcpyPairs.find(base);
  if (itr == _memcpyPairs.end())
    return;

  SmallVector<MemcpyPair, 1> pairs(itr->second);
  for (const MemcpyPair &p : pairs) {
    if (k < p.srcOff || (p.len && k >= p.srcOff + *p.len))
      continue;
    NodeIndex dBase = nodeFactory.getRawFieldBase(p.dst);
    uint64_t dOff = nodeFactory.getFieldOffset(p.dst);
    NodeIndex to = fieldObjectAt(dBase, int64_t(dOff + (k - p.srcOff)), 0);
    constraints.emplace_back(AndersConstraint::COPY, to, fieldObj);
  }
}

/// solveConstraints - This stage iteratively processes the constraints list
/// propagating constraints (adding edges to the Nodes in the points-to graph)
/// until a fixed point is reached.
///
/// We use a variant of the technique called "Lazy Cycle Detection", which is
/// described in "The Ant and the Grasshopper: Fast and Accurate Pointer
/// Analysis for Millions of Lines of Code. In Programming Language Design and
/// Implementation (PLDI), June 2007."
/// The paper describes performing cycle detection one node at a time, which can
/// be expensive if there are no cycles, but there are long chains of nodes that
/// it heuristically believes are cycles (because it will DFS from each node
/// without state from previous nodes).
/// Instead, we use the heuristic to build a worklist of nodes to check, then
/// cycle detect them all at the same time to do this more cheaply.  This
/// catches cycles slightly later than the original technique did, but does it
/// make significantly cheaper.
///
/// Calls whose targets are only known now (indirect calls, escaped functions,
/// thread routines) and memcpy contents are bound when a node's delta reaches
/// them; the constraints they add are inserted into the graph as they appear.
void Andersen::solveConstraints() {
  // We'll do offline HCD first
  OfflineCycleDetector offlineInfo(constraints, nodeFactory);
  if (EnableHCD)
    offlineInfo.run();

  // Offline HCD may have merged nodes: keep every deferred call on a representative
  {
    DenseMap<NodeIndex, SmallVector<DeferredCall, 1>> rekeyed;
    for (auto &entry : _deferredCalls) {
      auto &target = rekeyed[nodeFactory.getMergeTarget(entry.first)];
      target.append(entry.second.begin(), entry.second.end());
    }
    _deferredCalls = std::move(rekeyed);
    _deferredAdded.clear();
  }

  SolverState state;
  _solver = &state;
  ConstraintGraph &constraintGraph = state.constraintGraph;
  DenseMap<NodeIndex, AndersPtsSet> &deltaPts = state.deltaPts;

  // Now build the constraint graph
  buildConstraintGraph(constraintGraph, constraints, nodeFactory, ptsGraph);
  state.flushed = constraints.size();

  // The set of nodes that LCD believes might be on a cycle
  DenseSet<NodeIndex> cycleCandidates;
  // The set of edges that LCD believes not on a cycle
  DenseSet<uint64_t> checkedEdges;

  DenseMap<NodeIndex, NodeIndex> updateMap;

  ptsGraph.reserve(nodeFactory.getNumNodes());
  deltaPts.reserve(nodeFactory.getNumNodes() * 2);
  for (auto const &mapping : ptsGraph)
    deltaPts[mapping.first] = mapping.second;

  constexpr unsigned LCD_THRESHOLD = 128;

  // Scan the node list, add it to work list if the node a representative and
  // can contribute to the calculation right now.
  for (auto const &mapping : ptsGraph) {
    NodeIndex node = mapping.first;
    if (nodeFactory.getMergeTarget(node) == node &&
        (constraintGraph.getNodeWithIndex(node) != nullptr || _deferredCalls.count(node)))
      state.currWorkList->enqueue(node);
  }

  const auto collapse = [this](NodeIndex dst, NodeIndex src) { collapseNodes(dst, src); };

  while (!state.currWorkList->isEmpty()) {
    // First we've got to check if there is any cycle candidates in the last
    // iteration. If there is, detect and collapse cycle
    if (EnableLCD && cycleCandidates.size() >= LCD_THRESHOLD) {
      // Detect and collapse cycles online
      OnlineCycleDetector cycleDetector(nodeFactory, constraintGraph, collapse,
                                        cycleCandidates);
      cycleDetector.run();
      cycleCandidates.clear();
      pruneEdges(checkedEdges, nodeFactory);
      flushResends();
    }

    while (!state.currWorkList->isEmpty()) {
      NodeIndex node = state.currWorkList->dequeue();
      node = nodeFactory.getMergeTarget(node);

      auto deltaItr = deltaPts.find(node);
      if (deltaItr == deltaPts.end() || deltaItr->second.isEmpty())
        continue;
      AndersPtsSet delta = std::move(deltaItr->second);
      deltaPts.erase(deltaItr);

      // This is where we perform HCD: check if node has a collapse target,
      // and if it does, merge them immediately
      if (EnableHCD) {
        NodeIndex collapseTarget = offlineInfo.getCollapseTarget(node);
        if (collapseTarget != AndersNodeFactory::InvalidIndex) {
          NodeIndex ctRep = nodeFactory.getMergeTarget(collapseTarget);
          // Here we have to pay special attention to whether the node
          // points-to itself.
          bool mergeSelf = false;
          AndersPtsSet ptsCopy = ptsGraph[node]; 
          for (auto v : ptsCopy) {
            NodeIndex vRep = nodeFactory.getMergeTarget(v);
            if (vRep == node) {
              mergeSelf = true;
              continue;
            }
            collapseNodes(nodeFactory.getMergeTarget(ctRep), vRep);
          }
          ctRep = nodeFactory.getMergeTarget(ctRep);
          if (mergeSelf && ctRep != node) {
            // node no longer exists; ctRep re-sends everything it now holds
            collapseNodes(ctRep, node);
            flushResends();
            continue;
          }
          flushResends();
        }
      }

      ConstraintGraphNode *cNode = constraintGraph.getNodeWithIndex(node);
      auto defItr = _deferredCalls.find(node);
      if (cNode == nullptr && defItr == _deferredCalls.end())
        continue;

      if (cNode) {
        // Copies: inserting edges below may rehash the graph under cNode
        auto loads = cNode->loads();
        auto stores = cNode->stores();
        auto geps = cNode->geps();

        for (auto v : delta) {
          if (v == nodeFactory.getNullObjectNode())
            continue;
          NodeIndex vRep = nodeFactory.getMergeTarget(v);
          for (auto const &dst : loads) {
            NodeIndex tgtNode = nodeFactory.getMergeTarget(dst.dst);
            if (constraintGraph.insertCopyEdge(vRep, tgtNode))
              propagate(vRep, tgtNode);
            // If we find that dst has been merged to elsewhere, remember this
            // fact to update the constraint graph later
            if (tgtNode != dst.dst)
              updateMap[dst.dst] = tgtNode;
          }

          for (auto const &src : stores) {
            if (isReadOnlyObject(v))
              break;
            NodeIndex srcNode = nodeFactory.getMergeTarget(src.dst);
            if (constraintGraph.insertCopyEdge(srcNode, vRep))
              propagate(srcNode, vRep);
            if (srcNode != src.dst)
              updateMap[src.dst] = srcNode;
          }

          for (auto const &gep : geps) {
            unsigned stride = gep.stride;
            if (stride == 0 && gep.offset != 0 && gepLeavesObject(v, gep.offset)) {
              if (!isReadOnlyObject(v))
                continue;
              stride = unsigned(std::llabs(gep.offset));
            }

            if (stride == 0 && isReadOnlyObject(v) && int64_t(nodeFactory.getFieldOffset(v)) + gep.offset < 0)
              continue;

            NodeIndex gepDst = nodeFactory.getMergeTarget(gep.dst);
            AndersPtsSet &dstPts = ptsGraph[gepDst];

            // a variable idx could potentially into constant memory..
            // the sound solution here is to point to each of the fields..
            llvm::SmallVector<NodeIndex, 8> tgts;
            if (stride != 0 && isReadOnlyObject(v)) {
              NodeIndex base = nodeFactory.getRawFieldBase(v);
              tgts.push_back(base);

              for (uint64_t k : nodeFactory.getFieldOffsets(base))
                tgts.push_back(fieldObjectAt(base, int64_t(k), 0));
            } else if (isReadOnlyObject(v)) {
              tgts.push_back(fieldObjectAt(nodeFactory.getRawFieldBase(v),
                int64_t(nodeFactory.getFieldOffset(v)) + gep.offset, 0));
            } else {
              if (stepIllTyped(v, gep.dst))
                continue;
              tgts.push_back(fieldObjectAt(v, gep.offset, stride));
            }

            for (NodeIndex fieldObj : tgts) {
              if (dstPts.insert(fieldObj)) {
                deltaPts[gepDst].insert(fieldObj);
                state.nextWorkList->enqueue(gepDst);
              }
            }
            if (gepDst != gep.dst)
              updateMap[gep.dst] = gepDst;
          }
        }

        // Now perform the load, store and gep edge updates
        if ((cNode = constraintGraph.getNodeWithIndex(node))) {
          for (auto const &mapping : updateMap) {
            cNode->replaceLoadEdge(mapping.first, mapping.second);
            cNode->replaceStoreEdge(mapping.first, mapping.second);
            cNode->replaceGEPEdge(mapping.first, mapping.second);
          }
        }
        updateMap.clear();
      }

      // Deferred calls on this node
      if (defItr != _deferredCalls.end()) {
        SmallVector<DeferredCall, 1> pending = defItr->second;
        for (NodeIndex v : delta)
          for (const DeferredCall &d : pending)
            fireDeferredCall(d, v);
      }
      flushNewConstraints();
      flushResends();

      if (nodeFactory.getMergeTarget(node) != node)
        continue;

      cNode = constraintGraph.getNodeWithIndex(node);
      if (cNode == nullptr)
        continue;

      // Finally, it's time to propagate pts-to info along the copy edges
      auto copies = cNode->copies();
      for (auto const &dst : copies) {
        NodeIndex tgtNode = nodeFactory.getMergeTarget(dst);
        if (node == tgtNode)
          continue;
        AndersPtsSet &tgtPtsSet = ptsGraph[tgtNode];

        AndersPtsSet newPts;
        if (delta.subtract(tgtPtsSet, newPts)) {
          tgtPtsSet.unionWith(newPts);
          deltaPts[tgtNode].unionWith(newPts);
          state.nextWorkList->enqueue(tgtNode);
        } else if (EnableLCD) {
          // This is where we do lazy cycle detection.
          // If this is a cycle candidate (equal points-to sets and this
          // particular edge has not been cycle-checked previously), add to
          // the list to check for cycles on the next iteration
          uint64_t edge = encodeEdge(node, tgtNode);
          if (!checkedEdges.count(edge)) {
            checkedEdges.insert(edge);
            cycleCandidates.insert(tgtNode);
          }
        }

        if (tgtNode != dst)
          updateMap[dst] = tgtNode;
      }

      // Now perform the copy edge updates
      if ((cNode = constraintGraph.getNodeWithIndex(node)))
        for (auto const &mapping : updateMap)
          cNode->replaceCopyEdge(mapping.first, mapping.second);
      updateMap.clear();
    }
    // Swap the current and the next worklist
    std::swap(state.currWorkList, state.nextWorkList);
  }

  _solver = nullptr;
}

bool Andersen::isReadOnlyObject(NodeIndex obj) const {
  if (obj == nodeFactory.getUniversalObjNode() || obj == nodeFactory.getNullObjectNode())
    return false;
  const GlobalVariable *gv = dyn_cast_or_null<GlobalVariable>(
    nodeFactory.getValueForNode(nodeFactory.getRawFieldBase(obj)));
  return gv && gv->isConstant();
}

static std::optional<std::array<uint64_t, 3>> arrayAt(Type *t, uint64_t off, const DataLayout &dl, uint64_t want = 0) {
  std::optional<std::array<uint64_t, 3>> found;
  uint64_t base = 0;
  for (unsigned depth = 0; t && depth < 16; depth++) {
    if (auto *st = dyn_cast<StructType>(t)) {
      if (st->isOpaque())
        break;
      const StructLayout *sl = dl.getStructLayout(st);
      if (off - base >= sl->getSizeInBytes())
        break;
      unsigned i = sl->getElementContainingOffset(off - base);
      base += sl->getElementOffset(i);
      t = st->getElementType(i);
    } else if (auto *at = dyn_cast<ArrayType>(t)) {
      uint64_t elem = dl.getTypeAllocSize(at->getElementType());
      if (elem == 0 || off - base >= elem * at->getNumElements())
        break;
      if (!want || elem == want)
        found = std::array<uint64_t, 3>{base, base + elem * at->getNumElements(), elem};
      base += ((off - base) / elem) * elem;
      t = at->getElementType();
    } else {
      break;
    }
  }
  return found;
}

std::optional<std::array<uint64_t, 3>> Andersen::arrayMember(NodeIndex base, uint64_t at, uint64_t want) const {
  if (!_layout)
    return std::nullopt;
  unsigned stride = nodeFactory.getObjectStride(base);
  if (stride && !_heapTypes)
    return std::nullopt;
  Type *type = nullptr;
  std::optional<std::array<uint64_t, 3>> found;
  if (const Value *site = nodeFactory.getValueForNode(base)) {
    if (auto *g = dyn_cast<GlobalVariable>(site))
      type = g->getValueType();
    else if (auto *a = dyn_cast<AllocaInst>(site); a && !a->isArrayAllocation())
      type = a->getAllocatedType();
    else if (_heapTypes && isa<CallBase>(site)) {
      if (const HeapLayout *l = _heapTypes->layoutOf(site))
        found = _heapTypes->memberAt(*l, at);
    }
  }
  if (type)
    found = arrayAt(type, at, *_layout, want);
  else if (want && found && (*found)[2] != want)
    found.reset();
  if (stride && found && (*found)[1] > stride)
    return std::nullopt;
  return found;
}

void Andersen::smashArray(NodeIndex base, const std::array<uint64_t, 3> &arr, uint64_t move) {
  if (!nodeFactory.addSmashed(base, arr[0], arr[1], std::gcd(move, arr[2])))
    return;
  SmallVector<uint64_t, 8> offsets(nodeFactory.getFieldOffsets(base));
  for (uint64_t o : offsets) {
    uint64_t c = nodeFactory.canonicalOffset(base, o);
    if (c == o)
      continue;
    NodeIndex was = nodeFactory.getFieldObjectIfExists(base, o);
    NodeIndex into = fieldObjectAt(base, int64_t(c), 0);
    if (was != AndersNodeFactory::InvalidIndex)
      collapseNodes(nodeFactory.getMergeTarget(into), nodeFactory.getMergeTarget(was));
  }
}

bool Andersen::stepIllTyped(NodeIndex obj, NodeIndex gepDst) const {
  if (!_layout)
    return false;

  auto *gop = dyn_cast_or_null<GEPOperator>(nodeFactory.getValueForNode(gepDst));
  if (!gop)
    return false;

  auto *E = dyn_cast<StructType>(gop->getSourceElementType());
  if (!E || E->isOpaque())
    return false;

  NodeIndex base = nodeFactory.getRawFieldBase(obj);
  const Value *v = nodeFactory.getValueForNode(base);
  if (!v)
    return false;

  Type *T = nullptr;
  if (auto *g = dyn_cast<GlobalVariable>(v))
    T = g->getValueType();
  else if (auto *a = dyn_cast<AllocaInst>(v); a && !a->isArrayAllocation())
    T = a->getAllocatedType();
  else if (isa<CallBase>(v)) {
    if (const HeapLayout *l = _heapTypes->layoutOf(v))
      T = l->type;
  }

  if (!T)
    return false;

  uint64_t off = nodeFactory.getFieldOffset(obj);

  // obj of elements
  if (unsigned st = nodeFactory.getObjectStride(base)) {
    if (auto *ar = dyn_cast<ArrayType>(T))
      T = ar->getElementType();
    if (_layout->getTypeAllocSize(T) != st) {

      // colapsed object: even though its offset doesn't matter here, the type does
      std::function<bool(Type *, int)> holds = [&](Type *t, int d) -> bool {
        if (t == E || d > 16)
          return true;
        
        if (auto *sty = dyn_cast<StructType>(t)) {
          if (sty->isOpaque())
            return true;

          for (Type *m : sty->elements())
            if (holds(m, d + 1))
              return true;
          return false;
        }

        if (auto *ar = dyn_cast<ArrayType>(t))
          return ar->getElementType()->isIntegerTy(8) || holds(ar->getElementType(), d + 1);
        return false;
      };
      return !holds(T, 0);
    }
    off %= st;
  }

  Type *t = T;
  uint64_t at = 0;
  for (int d = 0; t && d < 16; d++) {
    if (t == E && off == at)
      return false;
    if (auto *st = dyn_cast<StructType>(t)) {
      if (st->isOpaque())
        return false;
      const StructLayout *sl = _layout->getStructLayout(st);
      if (off - at >= sl->getSizeInBytes())
        return false;
      unsigned i = sl->getElementContainingOffset(off - at);
      at += sl->getElementOffset(i);
      t = st->getElementType(i);
    } else if (auto *ar = dyn_cast<ArrayType>(t)) {
      if (ar->getElementType()->isIntegerTy(8))
        return false;
      uint64_t el = _layout->getTypeAllocSize(ar->getElementType());
      if (!el)
        return false;
      at += ((off - at) / el) * el;
      t = ar->getElementType();
    } else {
      return true;
    }
  }
  return false;
}