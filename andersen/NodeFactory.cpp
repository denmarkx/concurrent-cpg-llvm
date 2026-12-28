#include "NodeFactory.h"
#include "NodeMapUtil.h"
#include "NodeMap.h"

#include "llvm/ADT/SmallVector.h"
#include "llvm/Analysis/ValueTracking.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/GlobalVariable.h"
#include "llvm/IR/InstrTypes.h"
#include "llvm/IR/Instruction.h"
#include "llvm/IR/Instructions.h"
#include "llvm/Support/raw_ostream.h"
#include <numeric>

using namespace llvm;

constexpr unsigned AndersNodeFactory::InvalidIndex = ~0u;

AndersNodeFactory::AndersNodeFactory() {
  // Note that we can't use std::vector::emplace_back() here because
  // AndersNode's constructors are private hence std::vector cannot see it

  // Node #0 is always the universal ptr: the ptr that we don't know anything
  // about.
  nodes.push_back(AndersNode(AndersNode::VALUE_NODE, 0));
  // Node #0 is always the universal obj: the obj that we don't know anything
  // about.
  nodes.push_back(AndersNode(AndersNode::OBJ_NODE, 1));
  // Node #2 always represents the null pointer.
  nodes.push_back(AndersNode(AndersNode::VALUE_NODE, 2));
  // Node #3 is the object that null pointer points to
  nodes.push_back(AndersNode(AndersNode::OBJ_NODE, 3));

  assert(nodes.size() == 4);
}

NodeIndex AndersNodeFactory::createValueNode(const Value *val, FieldType fields, bool isDerived) {
  unsigned nextIdx = nodes.size();
  if (val != nullptr) {
    assert(!valueNodeMap.contains(val, fields) &&
           "Trying to insert two mappings to valueNodeMap!");
    valueNodeMap.insert(val, fields, nextIdx);
  }
  nodes.push_back(AndersNode(AndersNode::VALUE_NODE, nextIdx, val, fields));
  if (!isDerived)
    createDerivedValueNode(val, nextIdx, nullptr);
  return nextIdx;
}

/*
 * For a value node whose value is an aggregate that contains a pointer,
 * this eagerly iterates through the aggregate type and creates derived node indices.
 * The original value is instead treated as a symbolic "base" value.
 *
 * Note: This is solving a different problem within field-sensitivity and has
 *       very little to do with GEPs, which is why this is exclusive to values only.
 *       Additionally, this is only for first-class aggregates: structs and arrays.
*/
void AndersNodeFactory::createDerivedValueNode(const Value *base, NodeIndex baseIdx, const Type* baseType) {
  if (!base) return;
  const Type *type = (baseType != nullptr) ? baseType : base->getType();

  if (!type->isAggregateType() || !NodeMapUtil::aggregateContainsPointer(type))
    return;

  SmallVector<NodeIndex, 4> childIdxs;
  for (FieldType &fields : NodeMapUtil::getAggregateFields(type)) {
    // If fields is strictly [0], then we use the base.
    if (fields.size() == 1 && fields[0] == 0) {
      // Technically, this is still a "child", but it's just the same thing.
      childIdxs.push_back(baseIdx);
      continue;
    };

    NodeIndex childIdx = createValueNode(base, fields, true);
    childIdxs.push_back(childIdx);
  }

  registerBaseAggregate(baseIdx, childIdxs);
  return;
}

NodeIndex AndersNodeFactory::createObjectNode(const Value *val, FieldType fields) {
  unsigned nextIdx = nodes.size();
  if (val != nullptr) {
    assert(!objNodeMap.contains(val) &&
           "Trying to insert two mappings to objNodeMap!");
    objNodeMap.insert(val, fields, nextIdx);
  }

  nodes.push_back(AndersNode(AndersNode::OBJ_NODE, nextIdx, val));
  return nextIdx;
}

NodeIndex AndersNodeFactory::createReturnNode(const llvm::Function *f) {
  auto existing = returnMap.find({f});
  if (existing != returnMap.end()) return existing->second;

  unsigned nextIdx = nodes.size();
  nodes.push_back(AndersNode(AndersNode::VALUE_NODE, nextIdx, f, {}));
  returnMap[{f}] = nextIdx;

  // These are a bit special since they can return aggregate ptrs:
  // We send an explicit base type as the func's ret type, but the base is still f.
  createDerivedValueNode(f, nextIdx, f->getReturnType());
  return nextIdx;
}

NodeIndex AndersNodeFactory::createVarargNode(const llvm::Function *f) {
  unsigned nextIdx = nodes.size();
  nodes.push_back(AndersNode(AndersNode::OBJ_NODE, nextIdx, f));

  assert(!varargMap.count(f) && "Trying to insert two mappings to varargMap!");
  varargMap[f] = nextIdx;

  return nextIdx;
}

void AndersNodeFactory::registerBaseAggregate(NodeIndex base, llvm::SmallVector<NodeIndex, 4> children) {
  assert(!_baseAggregateMap.contains(base) && "Trying to register base aggregate more than once.");
  _baseAggregateMap[base] = std::move(children);
}

bool AndersNodeFactory::isBaseAggregate(NodeIndex base) const {
  return _baseAggregateMap.contains(base);
}

const llvm::ArrayRef<NodeIndex> AndersNodeFactory::getAggregateChildren(NodeIndex base) const {
  if (!_baseAggregateMap.contains(base)) return {};
  return _baseAggregateMap.at(base);
}

const llvm::SmallVector<NodeIndex, 4>& AndersNodeFactory::getFields(NodeIndex idx) const {
  assert(idx < nodes.size() && "Invalid node index sent to getFields.");
  return nodes[idx].getFields();
}

NodeIndex AndersNodeFactory::getValueNodeFor(const Value *val, FieldType fields) {
  if (const Constant *c = dyn_cast<Constant>(val)) {
    if (!isa<GlobalValue>(c)) {
      if (valueNodeMap.contains(c, fields))
        return valueNodeMap.get(c, fields);
      return getValueNodeForConstant(c);
    }
    if (isa<GlobalAlias>(c))
      return getValueNodeForAlias(c, fields);
    return valueNodeMap.get(val, fields);
  }
  return valueNodeMap.get(val, fields);
}

NodeIndex AndersNodeFactory::getValueNodeForAlias(const llvm::Constant *c, FieldType fields) {
  if (const GlobalAlias *ga = dyn_cast<GlobalAlias>(c))
    return getValueNodeForAlias(ga->getAliasee(), fields);
  return getValueNodeFor(c, fields);
}

NodeIndex AndersNodeFactory::getValueNodeForConstant(const llvm::Constant *c, FieldType fields) {
  assert(isa<PointerType>(c->getType()) && "Not a constant pointer!");

  if (isa<ConstantPointerNull>(c) || isa<UndefValue>(c))
    return getNullPtrNode();
  else if (const GlobalValue *gv = dyn_cast<GlobalValue>(c))
    return getValueNodeFor(gv, fields);
  llvm_unreachable("Unknown constant pointer!");
  return InvalidIndex;
}

NodeIndex AndersNodeFactory::getObjectNodeFor(const Value *val, FieldType fields) const {
  if (const Constant *c = dyn_cast<Constant>(val)) {
    if (!isa<GlobalValue>(c))
      return getObjectNodeForConstant(c, fields);
    if (isa<GlobalAlias>(c))
      return getObjectNodeForAlias(c, fields);
    return objNodeMap.get(val, fields);
  }
  return objNodeMap.get(val, fields);
}

NodeIndex AndersNodeFactory::getObjectNodeForAlias(const llvm::Constant *c, FieldType fields) const {
  assert(isa<PointerType>(c->getType()) && "Not a constant pointer!");
  if (const GlobalAlias *ga = dyn_cast<GlobalAlias>(c))
    return getObjectNodeForAlias(ga->getAliasee(), fields);
  if (isa<GlobalValue>(c))
    return getObjectNodeFor(c, fields);

  return InvalidIndex;
}

NodeIndex
AndersNodeFactory::getObjectNodeForConstant(const llvm::Constant *c, FieldType fields) const {
  assert(isa<PointerType>(c->getType()) && "Not a constant pointer!");

  if (isa<ConstantPointerNull>(c))
    return getNullObjectNode();
  else if (const GlobalValue *gv = dyn_cast<GlobalValue>(c))
    return getObjectNodeFor(gv, fields);
  return InvalidIndex;
}

NodeIndex AndersNodeFactory::getReturnNodeFor(const llvm::Function *f) const {
  auto itr = returnMap.find({f});
  return itr != returnMap.end()
    ? itr->second
    : InvalidIndex;
}

NodeIndex AndersNodeFactory::getVarargNodeFor(const llvm::Function *f) const {
  auto itr = varargMap.find(f);
  return itr != varargMap.end()
    ? itr->second
    : InvalidIndex;
}

void AndersNodeFactory::mergeNode(NodeIndex n0, NodeIndex n1) {
  assert(n0 < nodes.size() && n1 < nodes.size());
  nodes[n1].mergeTarget = n0;
}

NodeIndex AndersNodeFactory::getMergeTarget(NodeIndex n) {
  assert(n < nodes.size());
  NodeIndex ret = nodes[n].mergeTarget;
  if (ret != n) {
    std::vector<NodeIndex> path(1, n);
    while (ret != nodes[ret].mergeTarget) {
      path.push_back(ret);
      ret = nodes[ret].mergeTarget;
    }
    for (auto idx : path)
      nodes[idx].mergeTarget = ret;
  }
  assert(ret < nodes.size());
  return ret;
}

NodeIndex AndersNodeFactory::getMergeTarget(NodeIndex n) const {
  assert(n < nodes.size());
  NodeIndex ret = nodes[n].mergeTarget;
  while (ret != nodes[ret].mergeTarget)
    ret = nodes[ret].mergeTarget;
  return ret;
}

void AndersNodeFactory::dumpNode(NodeIndex idx) const {
  const AndersNode n = nodes.at(idx);
  if (n.type == AndersNode::VALUE_NODE)
    errs() << "[V ";
  else if (n.type == AndersNode::OBJ_NODE)
    errs() << "[O ";
  else
    assert(false && "Wrong type number!");
  errs() << "\033[38;2;174;245;184m#" << n.idx << "\033[0m";
  if (n.hasFields()) {
    errs() << ", Fields: ";
    n.printFields();
  }
  errs() << "]";
}

void AndersNodeFactory::dumpNodeInfo() const {
  errs() << "\n----- Print AndersNodeFactory Info -----\n";
  errs() << "Value Node Map:\n";

  for (auto const &node : nodes) {
    dumpNode(node.getIndex());
    errs() << ", val = ";
    const Value *val = node.getValue();
    if (val == nullptr)
      errs() << "nullptr";
    else if (isa<Function>(val))
      errs() << "  <func> " << val->getName();
    else
      errs() << *val;
    errs() << "\n";
  }

  errs() << "\nReturn Map:\n";
  for (auto const &mapping : returnMap)
    errs() << mapping.first->getName() << "  -->>  [Node #" << mapping.second
           << "]\n";
  errs() << "\nVararg Map:\n";
  for (auto const &mapping : varargMap)
    errs() << mapping.first->getName() << "  -->>  [Node #" << mapping.second
           << "]\n";
  errs() << "----- End of Print -----\n";
}

void AndersNodeFactory::dumpRepInfo() const {
  errs() << "\n----- Print Node Merge Info -----\n";
  for (NodeIndex i = 0, e = nodes.size(); i < e; ++i) {
    NodeIndex rep = getMergeTarget(i);
    if (rep != i)
      errs() << i << " -> " << rep << "\n";
  }
  errs() << "----- End of Print -----\n";
}

NodeIndex AndersNodeFactory::getFieldObjectAt(NodeIndex obj, int64_t offset, unsigned int stride, unsigned int &needStride) {
  needStride = 0;

  if (obj == UniversalObjIndex || obj == NullObjectIndex)
    return obj;
  if (const Value *v = getValueForNode(obj); v && isa<Function>(v))
    return obj;

  NodeIndex base = getRawFieldBase(obj);
  int64_t off = int64_t(getFieldOffset(obj)) + offset;
  unsigned int cur = getObjectStride(base);
  unsigned int want = std::gcd(cur, stride);

  if (want == 0 && offset < 0)
    want = 1;

  if (want != cur) {
    needStride = want;
    return InvalidIndex;
  }

  if (cur)
    off = ((off % int64_t(cur)) + int64_t(cur)) % int64_t(cur);
  if (off >= 0)
    off = int64_t(canonicalOffset(base, uint64_t(off)));

  if (off == 0)
    return base;

  auto key = std::make_pair(base, uint64_t(off));
  auto it = _fieldObjectMap.find(key);
  if (it != _fieldObjectMap.end())
    return it->second;

  NodeIndex fieldObj = createObjectNode();
  _fieldObjectMap[key] = fieldObj;
  fieldObjectBaseMap[fieldObj] = base;
  _fieldObjectOffsetMap[fieldObj] = uint64_t(off);
  _baseFieldOffsets[base].push_back(uint64_t(off));
  return fieldObj;
}

uint64_t AndersNodeFactory::getFieldOffset(NodeIndex obj) const {
  auto it = _fieldObjectOffsetMap.find(obj);
  return it == _fieldObjectOffsetMap.end() ? 0 : it->second;
}

NodeIndex AndersNodeFactory::getRawFieldBase(NodeIndex obj) const {
  auto it = fieldObjectBaseMap.find(obj);
  return it == fieldObjectBaseMap.end() ? obj : it->second;
}

unsigned int AndersNodeFactory::getObjectStride(NodeIndex base) const {
  return _objectStrideMap.lookup(base);
}

void AndersNodeFactory::setObjectStride(NodeIndex base, unsigned int s) {
  _objectStrideMap[base] = s;
}

ArrayRef<uint64_t> AndersNodeFactory::getFieldOffsets(NodeIndex base) const {
  auto it = _baseFieldOffsets.find(base);
  if (it == _baseFieldOffsets.end())
    return {};
  return it->second;
}

bool AndersNodeFactory::hasValueNode(const Value *v) const {
  return valueNodeMap.contains(v);
}

NodeIndex AndersNodeFactory::lookupValueNode(const Value *v) const {
  return valueNodeMap.get(v);
}

NodeIndex AndersNodeFactory::getFieldObjectIfExists(NodeIndex base, uint64_t offset) const {
  if (offset == 0) return base;
  auto it = _fieldObjectMap.find(std::make_pair(base, offset));
  return it == _fieldObjectMap.end() ? InvalidIndex : it->second;
}

uint64_t AndersNodeFactory::canonicalOffset(NodeIndex base, uint64_t offset) const {
  auto it = _smashed.find(base);
  if (it == _smashed.end())
    return offset;

  for (const auto &r : it->second) {
    if (offset >= r[0] && offset < r[1]) {
      return r[0] + (offset - r[0]) % r[2];
    }
  }
  return offset;
}

bool AndersNodeFactory::addSmashed(NodeIndex base, uint64_t start, uint64_t end, uint64_t step) {
  auto &v = _smashed[base];
  for (auto &r : v) {
    if (r[0] == start && r[1] == end) {
      if (step % r[2] == 0)
        return false;
      r[2] = std::gcd(r[2], step);
      return true;
    }
  }
  v.push_back({start, end, step});
  return true;
}

std::optional<std::pair<uint64_t, uint64_t>> AndersNodeFactory::smashedRange(NodeIndex base, uint64_t off) const {
  auto it = _smashed.find(base);
  if (it == _smashed.end())
    return std::nullopt;

  for (const auto &r : it->second) {
    if (off >= r[0] && off < r[1])
      return std::make_pair(r[0], r[1]);
  }
  return std::nullopt;
}

NodeIndex AndersNodeFactory::getObjectForCall(const llvm::Value *cs) {
  NodeIndex o = getObjectNodeFor(cs);
  return o != InvalidIndex ? o : createObjectNode(cs);
}
