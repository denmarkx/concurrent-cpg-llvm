#ifndef ANDERSEN_NODE_FACTORY_H
#define ANDERSEN_NODE_FACTORY_H

#include "NodeMap.h"
#include "llvm/ADT/ArrayRef.h"
#include "llvm/ADT/DenseMap.h"
#include "llvm/ADT/SmallSet.h"
#include "llvm/ADT/Hashing.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/DataLayout.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/InstrTypes.h"
#include "llvm/IR/Value.h"
#include <climits>

using namespace llvm;

#include <vector>
#include <utility>

// AndersNode class - This class is used to represent a node in the constraint
// graph.  Due to various optimizations, it is not always the case that there is
// always a mapping from a Node to a Value. (In particular, we add artificial
// Node's that represent the set of pointed-to variables shared for each
// location equivalent Node. Ordinary clients are not allowed to create
// AndersNode objects. To guarantee index consistency, AndersNodes (and its
// subclasses) instances should only be created through AndersNodeFactory.
typedef unsigned NodeIndex;
class AndersNode {
public:
  enum AndersNodeType { VALUE_NODE, OBJ_NODE };

private:
  AndersNodeType type;
  NodeIndex idx, mergeTarget;
  const llvm::Value *value;
  llvm::SmallVector<unsigned int, 4> _fields;

public:
  AndersNode(AndersNodeType t, unsigned i,
    const llvm::Value *v = nullptr, llvm::SmallVector<unsigned int, 4> fields={})
      : type(t), idx(i), mergeTarget(i), value(v), _fields(fields) {}
  NodeIndex getIndex() const { return idx; }
  const llvm::Value *getValue() const { return value; }
  const llvm::SmallVector<unsigned int, 4>& getFields() const { return _fields; }

  void printFields() const {
    errs() << "[";
    unsigned int fieldsSize = _fields.size();
    for (unsigned int i=0; i < fieldsSize-1; i++)
      errs() << _fields[i] << ", ";
    if (fieldsSize > 0)
      errs() << _fields[fieldsSize-1];
    errs() << "]";
  }

  bool hasFields() const {
    return _fields.size() > 0;
  }

  friend class AndersNodeFactory;
};

// This is the factory class of AndersNode
// It use a vectors to hold all Nodes in the program
// Since vectors may invalidate all element pointers/iterators when resizing, it
// is impossible to return AndersNode* in public interfaces without using
// std::unique_ptr and heap allocations. Therefore, we use plain integers to
// represent nodes for public functions like createXXX and getXXX. This is ugly,
// but it is efficient.

class AndersNodeFactory {
public:
  // The largest unsigned int is reserved for invalid index
  static const unsigned InvalidIndex;

private:
  // The set of nodes
  std::vector<AndersNode> nodes;

  // Some special indices
  static const NodeIndex UniversalPtrIndex = 0;
  static const NodeIndex UniversalObjIndex = 1;
  static const NodeIndex NullPtrIndex = 2;
  static const NodeIndex NullObjectIndex = 3;

  // valueNodeMap - This map indicates the AndersNode* that a particular Value*
  // corresponds to
  NodeMap valueNodeMap;

  // ObjectNodes - This map contains entries for each memory object in the
  // program: globals, alloca's and mallocs. We are able to represent them as
  // llvm::Value* because we're modeling the heap with the simplest
  // allocation-site approach
  NodeMap objNodeMap;

  // returnMap - This map contains an entry for each function in the program
  // that returns a ptr.
  llvm::DenseMap<const llvm::Function *, NodeIndex> returnMap;

  // varargMap - This map contains the entry used to represent all pointers`
  // passed through the varargs portion of a function call for a particular
  // function.  An entry is not present in this map for functions that do not
  // take variable arguments.
  llvm::DenseMap<const llvm::Function *, NodeIndex> varargMap;

  // _baseAggregateMap: For the case of %load { ptr, ptr } ...,
  // we create new value nodes for both pointers (load.0, load.1), void the constraint
  // for %load, and create the relation {load: [load.0, load.1]} here.
  llvm::DenseMap<NodeIndex, SmallVector<NodeIndex, 4>> _baseAggregateMap;

  // _globalFieldMap: Since we already eagerly create values for global aggregates,
  // ..and we may need them during constraint collection, they are kept in here.
  llvm::DenseMap<NodeIndex, SmallVector<FieldType, 4>> _globalFieldMap;

  DenseMap<NodeIndex, NodeIndex> fieldObjectBaseMap;

  llvm::DenseMap<std::pair<NodeIndex, uint64_t>, NodeIndex> _fieldObjectMap;
  llvm::DenseMap<NodeIndex, uint64_t> _fieldObjectOffsetMap;
  llvm::DenseMap<NodeIndex, SmallVector<uint64_t, 4>> _baseFieldOffsets;
  llvm::DenseMap<NodeIndex, unsigned int> _objectStrideMap;
  llvm::DenseMap<NodeIndex, llvm::SmallVector<std::array<uint64_t, 3>, 2>> _smashed;

public:
  AndersNodeFactory();

  // Factory methods
  NodeIndex createValueNode(const llvm::Value *val = nullptr,  FieldType fields={}, bool isDerived=false);
  NodeIndex createObjectNode(const llvm::Value *val = nullptr, FieldType fields={});
  NodeIndex createReturnNode(const llvm::Function *f);
  NodeIndex createVarargNode(const llvm::Function *f);
  void createDerivedValueNode(const llvm::Value*, NodeIndex, const Type* = nullptr);

  // Map lookup interfaces (return InvalidIndex if value not found)
  NodeIndex getValueNodeFor(const llvm::Value *val,  FieldType fields={});
  NodeIndex getValueNodeForConstant(const llvm::Constant *c,  FieldType fields={});
  NodeIndex getValueNodeForAlias(const llvm::Constant *c, FieldType fields={});
  NodeIndex getObjectNodeFor(const llvm::Value *val,  FieldType fields={}) const;
  NodeIndex getObjectNodeForConstant(const llvm::Constant *c,  FieldType fields={}) const;
  NodeIndex getObjectNodeForAlias(const llvm::Constant *c, FieldType fields={}) const;
  NodeIndex getObjectForCall(const llvm::Value *cs);
  NodeIndex getReturnNodeFor(const llvm::Function *f) const;
  NodeIndex getVarargNodeFor(const llvm::Function *f) const;

  NodeIndex getFieldBaseObject(NodeIndex fieldObj) const;
  NodeIndex getFieldObjectAt(NodeIndex obj, int64_t offset, unsigned int stride, unsigned int &needStride);
  uint64_t getFieldOffset(NodeIndex obj) const;
  NodeIndex getRawFieldBase(NodeIndex obj) const;
  ArrayRef<uint64_t> getFieldOffsets(NodeIndex base) const;
  NodeIndex getFieldObjectIfExists(NodeIndex base, uint64_t offset) const;

  unsigned int getObjectStride(NodeIndex base) const;
  void setObjectStride(NodeIndex base, unsigned int s);
  uint64_t canonicalOffset(NodeIndex base, uint64_t off) const;
  std::optional<std::pair<uint64_t, uint64_t>> smashedRange(NodeIndex base, uint64_t off) const;
  bool addSmashed(NodeIndex base, uint64_t start, uint64_t end, uint64_t step);

  bool hasValueNode(const Value *v) const;
  NodeIndex lookupValueNode(const Value *v) const;

  // Aggregate-related functions:
  void registerBaseAggregate(NodeIndex, llvm::SmallVector<NodeIndex, 4>);
  bool isBaseAggregate(NodeIndex) const;

  const llvm::ArrayRef<NodeIndex> getAggregateChildren(NodeIndex) const;
  const llvm::SmallVector<NodeIndex, 4>& getFields(NodeIndex) const;

  // Node merge interfaces
  void mergeNode(NodeIndex n0, NodeIndex n1); // Merge n1 into n0
  NodeIndex getMergeTarget(NodeIndex n);
  NodeIndex getMergeTarget(NodeIndex n) const;

  // Pointer arithmetic
  bool isObjectNode(NodeIndex i) const {
    return (nodes.at(i).type == AndersNode::OBJ_NODE);
  }

  // Special node getters
  NodeIndex getUniversalPtrNode() const { return UniversalPtrIndex; }
  NodeIndex getUniversalObjNode() const { return UniversalObjIndex; }
  NodeIndex getNullPtrNode() const { return NullPtrIndex; }
  NodeIndex getNullObjectNode() const { return NullObjectIndex; }

  // Value getters
  const llvm::Value *getValueForNode(NodeIndex i) const {
    return nodes.at(i).getValue();
  }

  // Size getters
  unsigned getNumNodes() const { return nodes.size(); }

  // For debugging purpose
  void dumpNode(NodeIndex) const;
  void dumpNodeInfo() const;
  void dumpRepInfo() const;
};

#endif
