#ifndef ANDERSEN_CYCLEDETECTOR_H
#define ANDERSEN_CYCLEDETECTOR_H

#include "GraphTraits.h"
#include "NodeMap.h"

#include "llvm/ADT/DenseMap.h"
#include "llvm/ADT/DenseSet.h"
#include "llvm/ADT/SmallVector.h"

#include <vector>

// An abstract base class that offers the functionality of detecting SCC in a
// graph Any concreate class that does cycle detection should inherit from this
// class, specifiy the GraphType, and implement all the abstract virtual
// functions
//
// Nuutila's algorithm with an explicit stack (Y1: the recursive version
// overflowed the call stack on long copy chains). Everything is keyed by
// NodeIndex (Y2): getRep may insert graph nodes, which moves the others.
template <class GraphType> class CycleDetector {
public:
  typedef AndersGraphTraits<GraphType> GraphTraits;
  typedef typename GraphTraits::NodeType NodeType;
  typedef typename GraphTraits::NodeIterator node_iterator;
  typedef typename GraphTraits::ChildIterator child_iterator;

private:
  // The SCC stack
  std::vector<NodeIndex> sccStack;
  // Map from NodeIndex to DFS number. Nodes that are not in the map are never
  // visited
  llvm::DenseMap<NodeIndex, unsigned> dfsNum;
  // The "inComponent" array in Nutilla's improved SCC algorithm
  llvm::DenseSet<NodeIndex> inComponent;
  // DFS timestamp
  unsigned timestamp;

  struct Frame {
    NodeIndex node;
    unsigned myTimeStamp;
    llvm::SmallVector<NodeIndex, 8> succs;
    unsigned next = 0;
  };

  void enter(NodeIndex n, std::vector<Frame> &stack) {
    assert(!dfsNum.count(n) && "Revisit the same node again?");
    Frame f{n, timestamp++, {}, 0};
  
    dfsNum[n] = f.myTimeStamp;
    NodeType *node = getRep(n);

    llvm::SmallVector<NodeIndex, 8> raw;
    for (auto itr = GraphTraits::child_begin(node), ite = GraphTraits::child_end(node);
         itr != ite; ++itr)
      raw.push_back(*itr);

    for (NodeIndex c : raw)
      f.succs.push_back(getRep(c)->getNodeIndex());
    stack.push_back(std::move(f));
  }

  // visiting each node and perform some task
  void visit(NodeIndex root) {
    std::vector<Frame> stack;
    enter(root, stack);
    while (!stack.empty()) {
      Frame &f = stack.back();
      if (f.next < f.succs.size()) {
        NodeIndex succ = f.succs[f.next++];
        if (!dfsNum.count(succ)) {
          enter(succ, stack);
          continue;
        }

        if (!inComponent.count(succ) && dfsNum[f.node] > dfsNum[succ])
          dfsNum[f.node] = dfsNum[succ];
        continue;
      }
      Frame done = std::move(f);
      stack.pop_back();
      finish(done);
      if (!stack.empty()) {
        NodeIndex parent = stack.back().node;
        if (!inComponent.count(done.node) && dfsNum[parent] > dfsNum[done.node])
          dfsNum[parent] = dfsNum[done.node];
      }
    }
  }

  void finish(const Frame &done) {
    // See if we have any cycle detected
    if (done.myTimeStamp != dfsNum[done.node]) {
      // If not, push the sccStack and go on
      sccStack.push_back(done.node);
      return;
    }

    // Cycle detected
    inComponent.insert(done.node);
    while (!sccStack.empty()) {
      NodeIndex cycleNode = sccStack.back();
      if (dfsNum[cycleNode] < done.myTimeStamp)
        break;

      processNodeOnCycle(cycleNode, done.node);
      inComponent.insert(cycleNode);
      sccStack.pop_back();
    }

    processCycleRepNode(done.node);
  }

protected:
  // Nodes may get merged during the analysis. This function returns the merge
  // target (if the node is merged into another node) or the node itself (if the
  // nodes has not been merged into another node)
  virtual NodeType *getRep(NodeIndex node) = 0;
  // Specify how to process the non-rep nodes if a cycle is found
  virtual void processNodeOnCycle(NodeIndex node, NodeIndex repNode) = 0;
  // Specify how to process the rep nodes if a cycle is found
  virtual void processCycleRepNode(NodeIndex node) = 0;

  // Running the cycle detection algorithm on a given graph G
  void runOnGraph(GraphType *graph) {
    assert(sccStack.empty() && "sccStack is not empty before cycle detection!");
    assert(dfsNum.empty() && "dfsNum is not empty before cycle detection!");
    assert(inComponent.empty() &&
           "inComponent is not empty before cycle detection!");

    // Collect the node ids first: getRep may insert into the graph.
    llvm::SmallVector<NodeIndex, 64> roots;
    for (auto itr = GraphTraits::node_begin(graph),
              ite = GraphTraits::node_end(graph);
         itr != ite; ++itr)
      roots.push_back(itr->getNodeIndex());

    for (NodeIndex i : roots) {
      NodeIndex rep = getRep(i)->getNodeIndex();
      if (!dfsNum.count(rep))
        visit(rep);
    }

    assert(sccStack.empty() && "sccStack not empty after cycle detection!");
  }

  // Running the cycle detection algorithm on a given graph node. This function
  // is used when walking through the entire graph is not the desirable
  // behavior.
  void runOnNode(NodeIndex node) {
    assert(sccStack.empty() && "sccStack is not empty before cycle detection!");

    NodeIndex rep = getRep(node)->getNodeIndex();
    if (!dfsNum.count(rep))
      visit(rep);

    assert(sccStack.empty() && "sccStack not empty after cycle detection!");
  }

  void releaseSCCMemory() {
    dfsNum.clear();
    inComponent.clear();
  }

public:
  CycleDetector() : timestamp(0) {}
  virtual ~CycleDetector() = default;

  // The public interface of running the detector
  virtual void run() = 0;
};

#endif