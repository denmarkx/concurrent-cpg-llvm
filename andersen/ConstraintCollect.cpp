#include "Andersen.h"
#include "Constraint.h"
#include "NodeFactory.h"
#include "NodeMapUtil.h"
#include "program/OperationSummary.h"

#include "llvm/ADT/StringSet.h"
#include "llvm/Analysis/ValueTracking.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/GlobalAlias.h"
#include "llvm/IR/InstIterator.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/PatternMatch.h"
#include <optional>

using namespace llvm;

/*
 * a - addr(base), where addr(base) comes from ptrtoint or a call to some func returning one of its arg's addr
*/
static bool isAddressOf(const Value *v, const Value *base, unsigned depth = 0) {
  v = v->stripPointerCasts();
  base = base->stripPointerCasts();
  if (auto *c = dyn_cast<CastInst>(v); c && c->getOpcode() != Instruction::PtrToInt && c->getType()->isIntegerTy())
    return isAddressOf(c->getOperand(0), base, depth);
  if (auto *pi = dyn_cast<PtrToIntOperator>(v))
    return pi->getPointerOperand()->stripPointerCasts() == base;
  if (auto *cb = dyn_cast<CallBase>(v); cb && depth < 2) {
    const Function *f = cb->getCalledFunction();
    if (!f || f->isDeclaration() || f->size() > 2)
      return false;
    for (const BasicBlock &bb : *f)
      if (auto *r = dyn_cast<ReturnInst>(bb.getTerminator()); r && r->getReturnValue())
        for (unsigned k = 0; k < cb->arg_size() && k < f->arg_size(); k++)
          if (cb->getArgOperand(k)->stripPointerCasts() == base && isAddressOf(r->getReturnValue(), f->getArg(k), depth + 1))
            return true;
  }
  return false;
}

static bool rebuildsOwnAddr(const Value *idx, const Value *base) {
  idx = idx->stripPointerCasts();
  while (auto *c = dyn_cast<CastInst>(idx))
    idx = c->getOperand(0);
  auto *b = dyn_cast<BinaryOperator>(idx);
  return b && b->getOpcode() == Instruction::Sub && isAddressOf(b->getOperand(1), base);
}

static bool isAddr(const Value *v) {
  v = v->stripPointerCasts();
  while (auto *c = dyn_cast<CastInst>(v)) {
    if (isa<PtrToIntInst>(c))
      return true;
    v = c->getOperand(0);
  }

  auto *ce = dyn_cast<ConstantExpr>(v);
  return ce && ce->getOpcode() == Instruction::PtrToInt;
}

// CollectConstraints - This stage scans the program, adding a constraint to the
// Constraints list for each instruction in the program that induces a
// constraint, and setting up the initial points-to graph.

void Andersen::collectConstraints(const Module &M) {
  _layout = &M.getDataLayout();
  _heapTypes = std::make_unique<HeapTypes>(*_layout);
  computeUserCode(M);
  computeAllocWrappers(M);

  // First, the universal ptr points to universal obj, and the universal obj
  // points to itself
  constraints.emplace_back(AndersConstraint::ADDR_OF,
                           nodeFactory.getUniversalPtrNode(),
                           nodeFactory.getUniversalObjNode());
  constraints.emplace_back(AndersConstraint::ADDR_OF,
                           nodeFactory.getUniversalObjNode(),
                           nodeFactory.getUniversalObjNode());

  // Next, the null pointer points to the null object.
  constraints.emplace_back(AndersConstraint::ADDR_OF,
                           nodeFactory.getNullPtrNode(),
                           nodeFactory.getNullObjectNode());

  constraints.emplace_back(AndersConstraint::LOAD,
                           nodeFactory.getUniversalPtrNode(),
                           nodeFactory.getUniversalPtrNode());
  constraints.emplace_back(AndersConstraint::STORE,
                           nodeFactory.getUniversalPtrNode(),
                           nodeFactory.getUniversalPtrNode());
  _deferredCalls[nodeFactory.getUniversalPtrNode()].push_back({DeferredCall::Escaped});

  // Next, add any constraints on global variables. Associate the address of the
  // global object as pointing to the memory for the global: &G = <G memory>
  collectConstraintsForGlobals(M);

  // Here is a notable point before we proceed:
  // For functions with non-local linkage type, theoretically we should not
  // trust anything that get passed to it or get returned by it. However,
  // precision will be seriously hurt if we do that because if we do not run a
  // -internalize pass before the -anders pass, almost every function is marked
  // external. We'll just assume that even external linkage will not ruin the
  // analysis result first

  for (auto const &f : M)
    scanFunction(&f);
}

// A pointer, a vector of pointers, or an aggregate that holds one.
static bool typeContainsPointer(const Type *t) {
    if (t->isPtrOrPtrVectorTy()) return true;
    if (t->isArrayTy()) return typeContainsPointer(t->getArrayElementType());
    if (t->isStructTy()) {
        for (unsigned i = 0; i < t->getStructNumElements(); ++i)
            if (typeContainsPointer(t->getStructElementType(i))) return true;
    }
    return false;
}

/*
 * Adds a constraint from idxB to idxA. When either side is an aggregate value,
 * its pointer elements are matched by their aggregate path; a single pointer
 * node on the other side is matched with every element.
*/
void Andersen::addConstraint(AndersConstraint::ConstraintType type,
    NodeIndex idxA, NodeIndex idxB) {
    bool aggA = nodeFactory.isBaseAggregate(idxA);
    bool aggB = nodeFactory.isBaseAggregate(idxB);

    if (!aggA && !aggB) {
        constraints.emplace_back(type, idxA, idxB);
        return;
    }

    if (aggA && aggB) {
        for (NodeIndex b : nodeFactory.getAggregateChildren(idxB)) {
            const FieldType &path = nodeFactory.getFields(b);
            for (NodeIndex a : nodeFactory.getAggregateChildren(idxA)) {
                if (nodeFactory.getFields(a) == path) {
                    constraints.emplace_back(type, a, b);
                    break;
                }
            }
        }
        return;
    }

    if (aggA) {
        for (NodeIndex a : nodeFactory.getAggregateChildren(idxA))
            constraints.emplace_back(type, a, idxB);
        return;
    }

    for (NodeIndex b : nodeFactory.getAggregateChildren(idxB))
        constraints.emplace_back(type, idxA, b);
}

void Andersen::scanFunction(const llvm::Function *f) {
  // First, create a value node for each instruction with pointer type. It is
  // necessary to do the job here rather than on-the-fly because an
  // instruction may refer to the value node defined before it (e.g. phi
  // nodes)
  for (const_inst_iterator itr = inst_begin(f), ite = inst_end(f); itr != ite;
       ++itr) {
    auto inst = &*itr.getInstructionIterator();
    if (typeContainsPointer(inst->getType()))
        nodeFactory.createValueNode(inst);
  }

  // Now, collect constraint for each relevant instruction, after giving the
  // constant operands that hold pointers their own nodes.
  for (const_inst_iterator itr = inst_begin(f), ite = inst_end(f); itr != ite;
       ++itr) {
    auto inst = &*itr.getInstructionIterator();
    for (const Use &op : inst->operands())
      if (const Constant *c = dyn_cast<Constant>(op))
        addConstantExprConstraints(c);
    collectConstraintsForInstruction(inst);
  }
}

void Andersen::collectConstraintsForGlobals(const Module &M) {
  // Create a pointer and an object for each global variable
  for (auto const &globalVal : M.globals()) {
    NodeIndex gVal = nodeFactory.createValueNode(&globalVal);
    NodeIndex gObj = nodeFactory.createObjectNode(&globalVal);
    constraints.emplace_back(AndersConstraint::ADDR_OF, gVal, gObj);
  }

  if (const GlobalVariable *g = M.getNamedGlobal(CellName))
    _cell = nodeFactory.getValueNodeFor(g);

  // Functions and function pointers are also considered global
  for (auto const &f : M) {
    setupFunctionConstraints(&f);
  }

  // Init globals here since an initializer may refer to a global var/func below it
  for (auto const &globalVal : M.globals()) {
    NodeIndex gObj = nodeFactory.getObjectNodeFor(&globalVal);
    assert(gObj != AndersNodeFactory::InvalidIndex &&
           "Cannot find global object!");

    if (globalVal.hasDefinitiveInitializer()) {
      addGlobalInitializerConstraints(gObj, globalVal.getInitializer());
    } else {
      // Defined in another translation unit (or replaceable at link time): its
      // contents are unknown, and code we cannot see knows its address.
      // a declared ptr global can pt to memory of its own outside the program
      // so we'll keep that away from universal
      if (globalVal.isDeclaration() && typeContainsPointer(globalVal.getValueType())) {
        NodeIndex outside = nodeFactory.createObjectNode();
        NodeIndex outsidePtr = nodeFactory.createValueNode();
        constraints.emplace_back(AndersConstraint::ADDR_OF, outsidePtr, outside);
        constraints.emplace_back(AndersConstraint::COPY, gObj, outsidePtr);
        constraints.emplace_back(AndersConstraint::COPY, outside, outsidePtr);
      } else {
        constraints.emplace_back(AndersConstraint::COPY, gObj,
                                 nodeFactory.getUniversalPtrNode());
        constraints.emplace_back(AndersConstraint::COPY, nodeFactory.getUniversalPtrNode(),
                                 nodeFactory.getValueNodeFor(&globalVal));
      }
    }
  }
}

void Andersen::setupFunctionConstraints(const Function *f) {
  // If f is an addr-taken function, create a pointer and constraint for it
  NodeIndex fObj = nodeFactory.createObjectNode(f);
  if (f->hasAddressTaken()) {
    NodeIndex fVal = nodeFactory.createValueNode(f);
    constraints.emplace_back(AndersConstraint::ADDR_OF, fVal, fObj);
  }

  if (f->isDeclaration() || f->isIntrinsic()) return;

  // Create return node
  if (typeContainsPointer(f->getFunctionType()->getReturnType()))
    nodeFactory.createReturnNode(f);

  // Create vararg node
  if (f->getFunctionType()->isVarArg())
    nodeFactory.createVarargNode(f);

  // Add nodes for all formal arguments.
  for (const Argument &arg : f->args())
    if (typeContainsPointer(arg.getType()))
      nodeFactory.createValueNode(&arg);
}

// Walks an initializer by byte offset: each pointer element is copied into the
// field object at its offset in the global.
void Andersen::addGlobalInitializerConstraints(NodeIndex objNode, const Constant *c,
                                               uint64_t offset) {
  if (!c)
    return;
  Type *type = c->getType();
  if (type->isPointerTy()) {
    if (isa<ConstantPointerNull>(c) || isa<UndefValue>(c))
      return;
    addConstantExprConstraints(c);
    NodeIndex rhsNode = nodeFactory.getValueNodeFor(c);
    if (rhsNode == AndersNodeFactory::InvalidIndex)
      rhsNode = nodeFactory.getUniversalPtrNode();
    unsigned needStride = 0;
    NodeIndex slot = nodeFactory.getFieldObjectAt(objNode, offset, 0, needStride);
    assert(needStride == 0 && "No strides are set during collection");
    constraints.emplace_back(AndersConstraint::COPY, slot, rhsNode);
    return;
  }
  if (!typeContainsPointer(type))
    return;
  if (StructType *st = dyn_cast<StructType>(type)) {
    const StructLayout *layout = _layout->getStructLayout(st);
    for (unsigned i = 0; i < st->getNumElements(); ++i)
      addGlobalInitializerConstraints(objNode, c->getAggregateElement(i),
                                      offset + layout->getElementOffset(i));
    return;
  }
  Type *elemTy = nullptr;
  uint64_t count = 0;
  if (ArrayType *at = dyn_cast<ArrayType>(type)) {
    elemTy = at->getElementType();
    count = at->getNumElements();
  } else if (FixedVectorType *vt = dyn_cast<FixedVectorType>(type)) {
    elemTy = vt->getElementType();
    count = vt->getNumElements();
  } else {
    return;
  }
  uint64_t size = _layout->getTypeAllocSize(elemTy);
  for (uint64_t i = 0; i < count; ++i)
    addGlobalInitializerConstraints(objNode, c->getAggregateElement(unsigned(i)),
                                    offset + i * size);
}

// One value node per constant that holds a pointer (constant expressions,
// constant aggregates and vectors), with the constraints that define it.
// getValueNodeFor finds these nodes before it reaches getValueNodeForConstant.
// Pointer-typed null and undef keep using the factory's null pointer node.
void Andersen::addConstantExprConstraints(const Constant *c) {
  if (isa<GlobalValue>(c))
    return;
  if (isa<ConstantAggregate>(c) || isa<ConstantExpr>(c))
    for (const Use &op : c->operands())
      addConstantExprConstraints(cast<Constant>(op));

  const ConstantExpr *ce = dyn_cast<ConstantExpr>(c);
  if (ce && ce->getOpcode() == Instruction::PtrToInt) {
    NodeIndex srcIndex = nodeFactory.getValueNodeFor(ce->getOperand(0));
    if (srcIndex != AndersNodeFactory::InvalidIndex)
      constraints.emplace_back(AndersConstraint::COPY, nodeFactory.getUniversalPtrNode(),
                               srcIndex);
    return;
  }

  Type *type = c->getType();
  if (!typeContainsPointer(type) || nodeFactory.hasValueNode(c))
    return;
  if (type->isPointerTy() && (isa<ConstantPointerNull>(c) || isa<UndefValue>(c)))
    return;

  NodeIndex cIndex = nodeFactory.createValueNode(c);

  if (ce) {
    switch (ce->getOpcode()) {
    case Instruction::GetElementPtr: {
      GEPOffset off = NodeMapUtil::getGEPOffset(cast<GEPOperator>(ce), *_layout);
      auto op = llvm::cast<GEPOperator>(ce);
      auto steps = NodeMapUtil::getGEPStepArrays(op, *_layout)[0];

      constraints.emplace_back(AndersConstraint::GEP, cIndex,
                               nodeFactory.getValueNodeFor(ce->getOperand(0)),
                               off.offset, off.stride, off.stride ? getGEPArrayId(steps) : ~0u);
      break;
    }
    case Instruction::BitCast:
    case Instruction::AddrSpaceCast:
      constraints.emplace_back(AndersConstraint::COPY, cIndex,
                               nodeFactory.getValueNodeFor(ce->getOperand(0)));
      break;
    case Instruction::IntToPtr:
      if (isa<ConstantInt>(ce->getOperand(0)))
        break;
      constraints.emplace_back(AndersConstraint::COPY, cIndex, nodeFactory.getUniversalPtrNode());
      break;
    default:
      constraints.emplace_back(AndersConstraint::COPY, cIndex,
                               nodeFactory.getUniversalPtrNode());
    }
    return;
  }

  if (const DSOLocalEquivalent *e = dyn_cast<DSOLocalEquivalent>(c)) {
    constraints.emplace_back(AndersConstraint::COPY, cIndex,
                             nodeFactory.getValueNodeFor(e->getGlobalValue()));
    return;
  }
  if (const NoCFIValue *e = dyn_cast<NoCFIValue>(c)) {
    constraints.emplace_back(AndersConstraint::COPY, cIndex,
                             nodeFactory.getValueNodeFor(e->getGlobalValue()));
    return;
  }
  if (type->isPointerTy())
    return;

  const auto copyElement = [&](NodeIndex dst, const Constant *e) {
    if (!e || e->isNullValue() || isa<UndefValue>(e))
      return;
    NodeIndex src = nodeFactory.getValueNodeFor(e);
    if (src != AndersNodeFactory::InvalidIndex)
      constraints.emplace_back(AndersConstraint::COPY, dst, src);
  };

  if (type->isAggregateType()) {
    // One child node per pointer element (createDerivedValueNode); zero and
    // undef aggregates get nodes too, with nothing in them.
    for (const FieldType &path : NodeMapUtil::getAggregateFields(type)) {
      const Constant *e = c;
      for (unsigned i : path)
        e = e ? e->getAggregateElement(i) : nullptr;
      copyElement(nodeFactory.getValueNodeFor(c, NodeMapUtil::nodeFields(path)), e);
    }
    return;
  }

  if (const FixedVectorType *vt = dyn_cast<FixedVectorType>(type))
    for (unsigned i = 0; i < vt->getNumElements(); ++i)
      copyElement(cIndex, c->getAggregateElement(i));
}

void Andersen::collectConstraintsForInstruction(const Instruction *inst) {
  _collectingAt = inst;
  if (const auto *si = dyn_cast<StoreInst>(inst); si && isCarrier(si->getValueOperand()->getType()))
    addBlobStore(si->getPointerOperand(), si->getValueOperand());
  if (const auto *ri = dyn_cast<ReturnInst>(inst); ri && ri->getReturnValue() && isCarrier(ri->getReturnValue()->getType()))
    constraints.emplace_back(AndersConstraint::COPY, retBlobOf(ri->getFunction()), blobOf(ri->getReturnValue()));

  switch (inst->getOpcode()) {
  case Instruction::Alloca: {
    NodeIndex valNode = nodeFactory.getValueNodeFor(inst);
    assert(valNode != AndersNodeFactory::InvalidIndex &&
           "Failed to find alloca value node");
    NodeIndex objNode = nodeFactory.createObjectNode(inst);
    constraints.emplace_back(AndersConstraint::ADDR_OF, valNode, objNode);
    break;
  }
  case Instruction::Call:
  case Instruction::Invoke:
  case Instruction::CallBr: {
    const CallBase *cb = dyn_cast<CallBase>(inst);
    assert(cb && "Something wrong with callsite?");
    addConstraintForCall(cb);
    break;
  }
  case Instruction::Ret: {
      if (inst->getNumOperands() == 0) break;
      if (!typeContainsPointer(inst->getOperand(0)->getType())) break;

      const Function *function = inst->getParent()->getParent();

      NodeIndex retIndex = nodeFactory.getReturnNodeFor(function);
      if (retIndex == AndersNodeFactory::InvalidIndex) break;

      NodeIndex valIndex = nodeFactory.getValueNodeFor(inst->getOperand(0));
      if (valIndex == AndersNodeFactory::InvalidIndex) break;

      addConstraint(AndersConstraint::COPY, retIndex, valIndex);
      break;
  }
  case Instruction::Load: {
    if (!typeContainsPointer(inst->getType()))
      break;
    NodeIndex opIndex = nodeFactory.getValueNodeFor(inst->getOperand(0));
    assert(opIndex != AndersNodeFactory::InvalidIndex &&
           "Failed to find load operand node");
    NodeIndex valIndex = nodeFactory.getValueNodeFor(inst);
    assert(valIndex != AndersNodeFactory::InvalidIndex &&
           "Failed to find load value node");
    if (!nodeFactory.isBaseAggregate(valIndex)) {
      constraints.emplace_back(AndersConstraint::LOAD, valIndex, opIndex);
      break;
    }
    // Aggregate value: one load per pointer element, from ptr + its offset
    for (NodeIndex child : nodeFactory.getAggregateChildren(valIndex)) {
      uint64_t off = NodeMapUtil::getAggregateOffset(inst->getType(),
                                                     nodeFactory.getFields(child), *_layout);
      NodeIndex at = opIndex;
      if (off) {
        at = nodeFactory.createValueNode();
        constraints.emplace_back(AndersConstraint::GEP, at, opIndex, int64_t(off), 0);
      }
      constraints.emplace_back(AndersConstraint::LOAD, child, at);
    }
    break;
  }
  case Instruction::Store: {
    const Value *val = inst->getOperand(0);
    if (!typeContainsPointer(val->getType()))
      break;

    NodeIndex dstIndex = nodeFactory.getValueNodeFor(inst->getOperand(1));

    assert(dstIndex != AndersNodeFactory::InvalidIndex && "Failed to find store dst node");
    if (!val->getType()->isAggregateType()) {
      NodeIndex srcIndex = nodeFactory.getValueNodeFor(val);
      assert(srcIndex != AndersNodeFactory::InvalidIndex && "Failed to find store src node");
      constraints.emplace_back(AndersConstraint::STORE, dstIndex, srcIndex);
      break;
    }

    // Aggregate value: one store per pointer element, to ptr + its offset
    for (const FieldType &path : NodeMapUtil::getAggregateFields(val->getType())) {
      NodeIndex elem = nodeFactory.getValueNodeFor(val, NodeMapUtil::nodeFields(path));
      if (elem == AndersNodeFactory::InvalidIndex)
        continue;
      uint64_t off = NodeMapUtil::getAggregateOffset(val->getType(), path, *_layout);
      NodeIndex at = dstIndex;
      if (off) {
        at = nodeFactory.createValueNode();
        constraints.emplace_back(AndersConstraint::GEP, at, dstIndex, int64_t(off), 0);
      }
      constraints.emplace_back(AndersConstraint::STORE, at, elem);
    }
    break;
  }
  case Instruction::GetElementPtr: {
    const GEPOperator *gep = cast<GEPOperator>(inst);
    NodeIndex srcIndex = nodeFactory.getValueNodeFor(gep->getPointerOperand());
    NodeIndex dstIndex = nodeFactory.getValueNodeFor(inst);
    assert(srcIndex != AndersNodeFactory::InvalidIndex &&
           dstIndex != AndersNodeFactory::InvalidIndex && "Failed to find gep nodes");

    if (gep->getNumIndices() == 1 && rebuildsOwnAddr(gep->idx_begin()->get(), gep->getPointerOperand())) {
      constraints.emplace_back(AndersConstraint::COPY, dstIndex, srcIndex);
      break;
    }

    // Byte offset and stride:
    auto steps = NodeMapUtil::getGEPSteps(gep, *_layout);
    auto arrays = NodeMapUtil::getGEPStepArrays(gep, *_layout);
    if (steps.size() == 1) {
      GEPOffset off = NodeMapUtil::getGEPOffset(gep, *_layout);
      uint32_t arr = off.stride ? getGEPArrayId(arrays[0]) : ~0u;
      constraints.emplace_back(AndersConstraint::GEP, dstIndex, srcIndex,
                               off.offset, off.stride, arr);
    } else {
      NodeIndex from = srcIndex;
      for (size_t k=0; k < steps.size(); k++) {
        NodeIndex to = k + 1 == steps.size() ? dstIndex : nodeFactory.createValueNode();
        uint32_t arr = ~0u;
        if (k < arrays.size() && steps[k].stride) {
          arr = getGEPArrayId(arrays[k]);
        }
        constraints.emplace_back(AndersConstraint::GEP, to, from, steps[k].offset, steps[k].stride, arr);
        from = to;
      }
    }
    break;
  }
  case Instruction::PHI: {
    if (!typeContainsPointer(inst->getType()))
      break;
    const PHINode *phiInst = cast<PHINode>(inst);
    NodeIndex dstIndex = nodeFactory.getValueNodeFor(phiInst);
    assert(dstIndex != AndersNodeFactory::InvalidIndex &&
           "Failed to find phi dst node");
    for (unsigned i = 0, e = phiInst->getNumIncomingValues(); i != e; ++i) {
      NodeIndex srcIndex = nodeFactory.getValueNodeFor(phiInst->getIncomingValue(i));
      assert(srcIndex != AndersNodeFactory::InvalidIndex &&
             "Failed to find phi src node");
      addConstraint(AndersConstraint::COPY, dstIndex, srcIndex);
    }
    break;
  }
  case Instruction::BitCast:
  case Instruction::AddrSpaceCast:
  case Instruction::Freeze: {
    if (!typeContainsPointer(inst->getType()))
      break;
    NodeIndex srcIndex = nodeFactory.getValueNodeFor(inst->getOperand(0));
    assert(srcIndex != AndersNodeFactory::InvalidIndex &&
           "Failed to find cast src node");
    NodeIndex dstIndex = nodeFactory.getValueNodeFor(inst);
    assert(dstIndex != AndersNodeFactory::InvalidIndex &&
           "Failed to find cast dst node");
    addConstraint(AndersConstraint::COPY, dstIndex, srcIndex);
    break;
  }
  case Instruction::IntToPtr: {
    // Get the node index for dst
    NodeIndex dstIndex = nodeFactory.getValueNodeFor(inst);
    assert(dstIndex != AndersNodeFactory::InvalidIndex &&
           "Failed to find inttoptr dst node");

    // We use pattern matching to look for a matching ptrtoint
    Value *op = inst->getOperand(0);

    // Try to follow the integer back
    {
      IntOrigin origin;
      DenseSet<const llvm::Value*> seen;

      intOrigin(op, origin, seen);
      if (!origin.unknown) {
        for (const Value *p : origin.ptrs) {
          NodeIndex srcIndex = nodeFactory.getValueNodeFor(p);
          if (srcIndex != AndersNodeFactory::InvalidIndex)
            constraints.emplace_back(AndersConstraint::COPY, dstIndex, srcIndex);
        }
        break;
      }
    }

    // Pointer copy: Y = inttoptr (ptrtoint X)
    Value *srcValue = nullptr;
    if (PatternMatch::match(
            op, PatternMatch::m_PtrToInt(PatternMatch::m_Value(srcValue)))) {
      NodeIndex srcIndex = nodeFactory.getValueNodeFor(srcValue);
      assert(srcIndex != AndersNodeFactory::InvalidIndex &&
             "Failed to find inttoptr src node");
      constraints.emplace_back(AndersConstraint::COPY, dstIndex, srcIndex);
      break;
    }

    // Pointer arithmetic: Y = inttoptr (ptrtoint (X) + offset)
    if (PatternMatch::match(
            op, PatternMatch::m_Add(
                    PatternMatch::m_PtrToInt(PatternMatch::m_Value(srcValue)),
                    PatternMatch::m_Value()))) {
      NodeIndex srcIndex = nodeFactory.getValueNodeFor(srcValue);
      assert(srcIndex != AndersNodeFactory::InvalidIndex &&
             "Failed to find inttoptr src node");
      constraints.emplace_back(AndersConstraint::COPY, dstIndex, srcIndex);
      break;
    }

    // Int possibly came through mem
    if (isCarrier(op->getType())) {
      constraints.emplace_back(AndersConstraint::COPY, dstIndex, blobOf(op));
      if (_cell != AndersNodeFactory::InvalidIndex)
        constraints.emplace_back(AndersConstraint::LOAD, dstIndex, _cell);
      break;
    }

    // Otherwise, we really don't know what dst points to
    if (!isInterior(inst->getFunction()))
      constraints.emplace_back(AndersConstraint::COPY, dstIndex,
                               nodeFactory.getUniversalPtrNode());

    break;
  }
  case Instruction::PtrToInt: {
    // the address escapes only if the int can reach code whose inttoptr
    // ..cannot be traced back to the origin.
    DenseSet<const llvm::Value*> seen;
    if (isInterior(inst->getFunction()) || !intMayEscape(inst, seen))
      break;
    NodeIndex srcIndex = nodeFactory.getValueNodeFor(inst->getOperand(0));
    assert(srcIndex != AndersNodeFactory::InvalidIndex &&
           "Failed to find ptrtoint src node");
    if (_cell != AndersNodeFactory::InvalidIndex)
      constraints.emplace_back(AndersConstraint::STORE, _cell, srcIndex);
    else
      constraints.emplace_back(AndersConstraint::COPY, nodeFactory.getUniversalPtrNode(), srcIndex);
    constraints.emplace_back(AndersConstraint::COPY,
                             nodeFactory.getUniversalPtrNode(), srcIndex);
    break;
  }
  case Instruction::Select: {
    if (!typeContainsPointer(inst->getType()))
      break;
    NodeIndex srcIndex1 = nodeFactory.getValueNodeFor(inst->getOperand(1));
    assert(srcIndex1 != AndersNodeFactory::InvalidIndex &&
           "Failed to find select src node 1");
    NodeIndex srcIndex2 = nodeFactory.getValueNodeFor(inst->getOperand(2));
    assert(srcIndex2 != AndersNodeFactory::InvalidIndex &&
           "Failed to find select src node 2");
    NodeIndex dstIndex = nodeFactory.getValueNodeFor(inst);
    assert(dstIndex != AndersNodeFactory::InvalidIndex &&
           "Failed to find select dst node");
    addConstraint(AndersConstraint::COPY, dstIndex, srcIndex1);
    addConstraint(AndersConstraint::COPY, dstIndex, srcIndex2);
    break;
  }
  case Instruction::VAArg: {
    if (!typeContainsPointer(inst->getType()))
      break;
    NodeIndex dstIndex = nodeFactory.getValueNodeFor(inst);
    assert(dstIndex != AndersNodeFactory::InvalidIndex &&
           "Failed to find va_arg dst node");

    NodeIndex vaIndex =
        nodeFactory.getVarargNodeFor(inst->getParent()->getParent());
    if (vaIndex == AndersNodeFactory::InvalidIndex)
      vaIndex = nodeFactory.getUniversalPtrNode();
    addConstraint(AndersConstraint::COPY, dstIndex, vaIndex);
    break;
  }
  case Instruction::ExtractValue: {
    if (!typeContainsPointer(inst->getType())) break;
    const ExtractValueInst *evi = cast<ExtractValueInst>(inst);
    const Value *aggOp = evi->getAggregateOperand();
    FieldType indices(evi->indices().begin(), evi->indices().end());

    // A pointer element: copy that element.
    if (!inst->getType()->isAggregateType()) {
      NodeIndex dstIndex = nodeFactory.getValueNodeFor(inst);
      NodeIndex srcIndex = nodeFactory.getValueNodeFor(aggOp, NodeMapUtil::nodeFields(indices));
      if (dstIndex != AndersNodeFactory::InvalidIndex &&
          srcIndex != AndersNodeFactory::InvalidIndex)
        constraints.emplace_back(AndersConstraint::COPY, dstIndex, srcIndex);
      break;
    }

    // A nested aggregate: element p of the result is element indices+p of the operand.
    for (const FieldType &path : NodeMapUtil::getAggregateFields(inst->getType())) {
      FieldType full(indices);
      full.append(path.begin(), path.end());
      NodeIndex dstIndex = nodeFactory.getValueNodeFor(inst, NodeMapUtil::nodeFields(path));
      NodeIndex srcIndex = nodeFactory.getValueNodeFor(aggOp, NodeMapUtil::nodeFields(full));
      if (dstIndex != AndersNodeFactory::InvalidIndex &&
          srcIndex != AndersNodeFactory::InvalidIndex)
        constraints.emplace_back(AndersConstraint::COPY, dstIndex, srcIndex);
    }
    break;
  }
  case Instruction::InsertValue: {
    if (!typeContainsPointer(inst->getType())) break;
    const InsertValueInst *ivi = cast<InsertValueInst>(inst);
    const Value *insertedVal = ivi->getInsertedValueOperand();
    const Value *aggOp = ivi->getAggregateOperand();
    FieldType indices(ivi->indices().begin(), ivi->indices().end());

    NodeIndex dstIndex = nodeFactory.getValueNodeFor(inst);
    NodeIndex aggIndex = nodeFactory.getValueNodeFor(aggOp);
    assert(dstIndex != AndersNodeFactory::InvalidIndex &&
           aggIndex != AndersNodeFactory::InvalidIndex && "Failed to find insertvalue nodes");
    addConstraint(AndersConstraint::COPY, dstIndex, aggIndex);

    // ...and the inserted value at its indices.
    if (!typeContainsPointer(insertedVal->getType()))
      break;
    if (!insertedVal->getType()->isAggregateType()) {
      NodeIndex elemIndex = nodeFactory.getValueNodeFor(inst, NodeMapUtil::nodeFields(indices));
      NodeIndex srcIndex = nodeFactory.getValueNodeFor(insertedVal);
      if (elemIndex != AndersNodeFactory::InvalidIndex &&
          srcIndex != AndersNodeFactory::InvalidIndex)
        constraints.emplace_back(AndersConstraint::COPY, elemIndex, srcIndex);
      break;
    }
    for (const FieldType &path : NodeMapUtil::getAggregateFields(insertedVal->getType())) {
      FieldType full(indices);
      full.append(path.begin(), path.end());
      NodeIndex elemIndex = nodeFactory.getValueNodeFor(inst, NodeMapUtil::nodeFields(full));
      NodeIndex srcIndex = nodeFactory.getValueNodeFor(insertedVal, NodeMapUtil::nodeFields(path));
      if (elemIndex != AndersNodeFactory::InvalidIndex &&
          srcIndex != AndersNodeFactory::InvalidIndex)
        constraints.emplace_back(AndersConstraint::COPY, elemIndex, srcIndex);
    }
    break;
  }
  case Instruction::ExtractElement: {
    if (!typeContainsPointer(inst->getType())) break;
    constraints.emplace_back(AndersConstraint::COPY, nodeFactory.getValueNodeFor(inst),
                             nodeFactory.getValueNodeFor(inst->getOperand(0)));
    break;
  }
  case Instruction::InsertElement: {
    if (!typeContainsPointer(inst->getType())) break;
    NodeIndex dstIndex = nodeFactory.getValueNodeFor(inst);
    constraints.emplace_back(AndersConstraint::COPY, dstIndex,
                             nodeFactory.getValueNodeFor(inst->getOperand(0)));
    constraints.emplace_back(AndersConstraint::COPY, dstIndex,
                             nodeFactory.getValueNodeFor(inst->getOperand(1)));
    break;
  }
  case Instruction::ShuffleVector: {
    if (!typeContainsPointer(inst->getType())) break;
    NodeIndex dstIndex = nodeFactory.getValueNodeFor(inst);
    constraints.emplace_back(AndersConstraint::COPY, dstIndex,
                             nodeFactory.getValueNodeFor(inst->getOperand(0)));
    constraints.emplace_back(AndersConstraint::COPY, dstIndex,
                             nodeFactory.getValueNodeFor(inst->getOperand(1)));
    break;
  }
  case Instruction::AtomicRMW: {
    const AtomicRMWInst *rmw = cast<AtomicRMWInst>(inst);
    if (!rmw->getType()->isPointerTy())
      break;
    NodeIndex ptrIndex = nodeFactory.getValueNodeFor(rmw->getPointerOperand());
    NodeIndex valIndex = nodeFactory.getValueNodeFor(rmw->getValOperand());
    NodeIndex oldIndex = nodeFactory.getValueNodeFor(inst);
    constraints.emplace_back(AndersConstraint::LOAD, oldIndex, ptrIndex);
    constraints.emplace_back(AndersConstraint::STORE, ptrIndex, valIndex);
    break;
  }
  case Instruction::AtomicCmpXchg: {
    const AtomicCmpXchgInst *cx = cast<AtomicCmpXchgInst>(inst);
    if (!cx->getNewValOperand()->getType()->isPointerTy())
      break;
    NodeIndex ptrIndex = nodeFactory.getValueNodeFor(cx->getPointerOperand());
    NodeIndex newIndex = nodeFactory.getValueNodeFor(cx->getNewValOperand());
    NodeIndex resIndex = nodeFactory.getValueNodeFor(inst);
    constraints.emplace_back(AndersConstraint::LOAD, resIndex, ptrIndex);
    constraints.emplace_back(AndersConstraint::STORE, ptrIndex, newIndex);
    break;
  }
  case Instruction::LandingPad: {
    NodeIndex dstIndex = nodeFactory.getValueNodeFor(inst);
    if (dstIndex != AndersNodeFactory::InvalidIndex)
      addConstraint(AndersConstraint::COPY, dstIndex, nodeFactory.getUniversalPtrNode());
    break;
  }
  case Instruction::Resume: {
    NodeIndex srcIndex = nodeFactory.getValueNodeFor(inst->getOperand(0));
    if (srcIndex != AndersNodeFactory::InvalidIndex)
      addConstraint(AndersConstraint::COPY, nodeFactory.getUniversalPtrNode(), srcIndex);
    break;
  }
  default: break;
  }
}

// Finds the callee. A direct call is bound now; an indirect call is bound by
// the solver for each function that enters the points-to set of the called
// pointer.
void Andersen::addConstraintForCall(const CallBase *cs) {
  // Inline asm may do anything with its pointer operands.
  if (cs->isInlineAsm()) {
    addConstraintForUnknownCall(cs);
    return;
  }

  const Value *calledValue = cs->getCalledOperand()->stripPointerCasts();
  if (const GlobalAlias *ga = dyn_cast<GlobalAlias>(calledValue))
    calledValue = ga->getAliaseeObject();
  if (const Function *f = dyn_cast_or_null<Function>(calledValue)) {   // Direct call
    addConstraintForCallee(cs, f);
    return;
  }

  NodeIndex calleeIndex = calledValue ? nodeFactory.getValueNodeFor(calledValue)
                                      : AndersNodeFactory::InvalidIndex;
  if (calleeIndex == AndersNodeFactory::InvalidIndex) {   // e.g. an ifunc
    addConstraintForUnknownCall(cs);
    return;
  }
  _deferredCalls[nodeFactory.getMergeTarget(calleeIndex)].push_back(
      {DeferredCall::Indirect, cs});
}

// There are two types of constraints to add for a function call:
// - ValueNode(callsite) = ReturnNode(call target)
// - ValueNode(formal arg) = ValueNode(actual arg)
// Called once per (call site, callee) pair, by addConstraintForCall for direct
// calls and by the solver for indirect ones.
void Andersen::addConstraintForCallee(const CallBase *cs, const Function *callee) {
  auto &targets = callTargets[cs];
  if (llvm::is_contained(targets, callee))
    return;
  targets.push_back(callee);

  if (addConstraintForPrimitive(cs, callee) && callee->isDeclaration())
    return;

  // allocation wrappers:
  if (auto w = _allocWrappers.find(callee); w != _allocWrappers.end()) {
    if (typeContainsPointer(cs->getType())) {
      NodeIndex ret = nodeFactory.getValueNodeFor(cs);
      if (ret != AndersNodeFactory::InvalidIndex) {
        constraints.emplace_back(AndersConstraint::ADDR_OF, ret, nodeFactory.getObjectForCall(cs));
        if (w->second >= 0 && unsigned(w->second) < cs->arg_size()) {
          NodeIndex old = nodeFactory.getValueNodeFor(cs->getArgOperand(w->second));
          if (old != AndersNodeFactory::InvalidIndex) {
            constraints.emplace_back(AndersConstraint::COPY, ret, old);
          }
        }
      }
    }
  }

  // allocators also get special treatment here directly.
  if (!callee->isDeclaration() && _primitives && _primitives->isAllocator(*callee)) {
    if (typeContainsPointer(cs->getType())) {
      NodeIndex ret = nodeFactory.getValueNodeFor(cs);
      if (ret != AndersNodeFactory::InvalidIndex)
        constraints.emplace_back(AndersConstraint::ADDR_OF, ret, nodeFactory.getObjectForCall(cs));
    }
    return;
  }

  if (callee->isDeclaration() || callee->isIntrinsic()) { // External library call
    // Handle libraries separately
    if (addConstraintForExternalLibrary(cs, callee))
      return;
    addConstraintForUnknownCall(cs);
  } else { // Non-external function call
    addArgumentConstraintForCall(cs, callee);
    addReturnConstraintForCall(cs, callee);
  }
}

void Andersen::addConstraintForUnknownCall(const CallBase *cs) {
  if (isInterior(cs->getFunction()))
    return;

  // a pure func doesnt have anything to model.
  if (const Function *f = cs->getCalledFunction(); f && f->isDeclaration()) {
    bool isPure = _primitives && _primitives->isPure(*f) & !typeContainsPointer(cs->getType());
    if (isPure || cs->doesNotReturn() || f->doesNotReturn())
      return;
  }
  unknownCalls.insert(cs);

  NodeIndex univIndex = nodeFactory.getUniversalPtrNode();

  // TODO: should move to extlib?
  static const llvm::StringSet<> retainers = {"putenv", "setvbuf", "setbuf", "setbuffer", "setlinebuf",
      "pthread_setspecific", "atexit", "on_exit", "signal", "sigaction", "bsd_signal", "sysv_signal",
      "__sysv_signal", "tsearch", "tfind", "hsearch", "hsearch_r", "insque", "setjmp", "_setjmp",
      "sigsetjmp", "__sigsetjmp", "makecontext", "swapcontext", "getcontext", "setcontext", "dl_iterate_phdr"};
  const Function *lib = cs->getCalledFunction();

  // sigaction copies *act and keeps the handler in the 1st field
  // ..but the handler escapes???
  if (lib && lib->isDeclaration() && (lib->getName() == "sigaction" || lib->getName() == "__sigaction") &&
      cs->arg_size() >= 3) {
    NodeIndex act = nodeFactory.getValueNodeFor(cs->getArgOperand(1));
    NodeIndex old = nodeFactory.getValueNodeFor(cs->getArgOperand(2));
    if (act != AndersNodeFactory::InvalidIndex) {
      NodeIndex handler = nodeFactory.createValueNode();
      constraints.emplace_back(AndersConstraint::LOAD, handler, act);
      addConstraint(AndersConstraint::COPY, univIndex, handler);
    }
    if (old != AndersNodeFactory::InvalidIndex)
      constraints.emplace_back(AndersConstraint::STORE, old, univIndex);
    return;
  }
  if (lib && lib->isDeclaration() && !retainers.contains(lib->getName())) {
    NodeIndex retIndex = typeContainsPointer(cs->getType()) ? nodeFactory.getValueNodeFor(cs) : AndersNodeFactory::InvalidIndex;
    if (retIndex != AndersNodeFactory::InvalidIndex)
      constraints.emplace_back(AndersConstraint::ADDR_OF, retIndex, nodeFactory.getObjectForCall(cs));
    for (const Use &arg : cs->args()) {
      if (!typeContainsPointer(arg->getType()))
        continue;
      NodeIndex argIndex = nodeFactory.getValueNodeFor(arg);
      if (argIndex == AndersNodeFactory::InvalidIndex)
        continue;
      if (isa<Function>(arg->stripPointerCasts()))
        addConstraint(AndersConstraint::COPY, univIndex, argIndex);
      else if (retIndex != AndersNodeFactory::InvalidIndex)
        addConstraint(AndersConstraint::COPY, retIndex, argIndex);
    }
    return;
  }

  for (const Use &arg : cs->args()) {
    if (!typeContainsPointer(arg->getType()))
      continue;
    NodeIndex argIndex = nodeFactory.getValueNodeFor(arg);
    if (argIndex != AndersNodeFactory::InvalidIndex)
      addConstraint(AndersConstraint::COPY, univIndex, argIndex);
  }
  if (typeContainsPointer(cs->getType())) {
    NodeIndex retIndex = nodeFactory.getValueNodeFor(cs);
    assert(retIndex != AndersNodeFactory::InvalidIndex && "Failed to find ret node!");
    addConstraint(AndersConstraint::COPY, retIndex, univIndex);
  }

  for (const Use &arg : cs->args()) {
    if (isCarrier(arg->getType()))
      constraints.emplace_back(AndersConstraint::COPY, univIndex, blobOf(arg));
  }

  if (isCarrier(cs->getType()))
    constraints.emplace_back(AndersConstraint::COPY, blobOf(cs), univIndex);
}

void Andersen::addReturnConstraintForCall(const CallBase *cs, const Function *f) {
  if (isCarrier(f->getReturnType()) && isCarrier(cs->getType()))
    constraints.emplace_back(AndersConstraint::COPY, blobOf(cs), retBlobOf(f));
  if (!typeContainsPointer(f->getReturnType()))
    return;
  NodeIndex retIndex = nodeFactory.getValueNodeFor(cs);
  if (retIndex == AndersNodeFactory::InvalidIndex)
    return;
  NodeIndex fRetIndex = nodeFactory.getReturnNodeFor(f);
  if (fRetIndex != AndersNodeFactory::InvalidIndex)
    addConstraint(AndersConstraint::COPY, retIndex, fRetIndex);
}

void Andersen::addArgumentConstraintForCall(const CallBase *cs, const Function *f) {
  Function::const_arg_iterator fItr = f->arg_begin();
  CallBase::User::const_op_iterator aItr = cs->arg_begin();

  while (fItr != f->arg_end() && aItr != cs->arg_end()) {
    const Argument *formal = &*fItr;
    const Value *actual = *aItr;

    if (isCarrier(formal->getType()) && isCarrier(actual->getType()))
      constraints.emplace_back(AndersConstraint::COPY, blobOf(formal), blobOf(actual));

    if (typeContainsPointer(formal->getType())) {
      NodeIndex fIndex = nodeFactory.getValueNodeFor(formal);
      assert(fIndex != AndersNodeFactory::InvalidIndex &&
             "Failed to find formal arg node!");

      if (typeContainsPointer(actual->getType())) {
        NodeIndex aIndex = nodeFactory.getValueNodeFor(actual);
        assert(aIndex != AndersNodeFactory::InvalidIndex &&
               "Failed to find actual arg node!");
        addConstraint(AndersConstraint::COPY, fIndex, aIndex);
      } else
        addConstraint(AndersConstraint::COPY, fIndex, nodeFactory.getUniversalPtrNode());
    }
    ++fItr, ++aItr;
  }

  // Copy all pointers passed through the varargs section to the varargs node
  if (f->getFunctionType()->isVarArg()) {
    NodeIndex vaIndex = nodeFactory.getVarargNodeFor(f);
    assert(vaIndex != AndersNodeFactory::InvalidIndex &&
           "Failed to find vararg node!");
    for (; aItr != cs->arg_end(); ++aItr) {
      const Value *actual = *aItr;
      if (!typeContainsPointer(actual->getType()))
        continue;
      NodeIndex aIndex = nodeFactory.getValueNodeFor(actual);
      assert(aIndex != AndersNodeFactory::InvalidIndex &&
             "Failed to find actual arg node!");
      addConstraint(AndersConstraint::COPY, vaIndex, aIndex);
    }
  }
}

llvm::SmallVector<const llvm::Function*, 2> Andersen::getNamedClosureRoutines(const llvm::Function &callee) const {
  llvm::SmallVector<const Function*, 2> out;
  if (!_primitives)
    return out;

  const Operation *p = _primitives->lookup(callee);
  const std::optional<ArgRef> &e = p ? (*p)[Role::ENTRY] : std::nullopt;
  if (!e || !e->closure)
    return out;

  std::string generic = p->fromWrapper ?
    p->generic :
    _primitives->match(callee).generic;
  ClosureRule rule = _primitives->getClosureRule(_primitives->getLanguage(callee));
  if (generic.empty() || rule == ClosureRule::NONE)
    return out;

  std::string want = rule == ClosureRule::EXACT ? generic : generic + "::operator()";
  for (const Function &g : *callee.getParent()) {
    if (!g.isDeclaration() && _primitives->getSymbolKey(g).key == want)
      out.push_back(&g);
  }

  return out;
}

void Andersen::computeUserCode(const Module &M) {
  _hasRows = _primitives != nullptr;
  if (!_hasRows)
    return;

  // function in operations.yaml stands in the for body
  auto standsIn = [&](const Function *f) {
    const Operation *p = _primitives->lookup(*f);
    return p && !p->fromWrapper;
  };

  SmallVector<const Function *, 32> work;
  auto add = [&](const Function *f) {
    if (f && !f->isDeclaration() && !standsIn(f) && _userCode.insert(f).second)
      work.push_back(f);
  };

  if (const Function *main = M.getFunction("main"))
    add(main);
  else
    for (const Function &f : M)
      if (!f.isDeclaration() && !f.hasLocalLinkage())
        add(&f);

  // the body of the closure itself is considered "user code"
  for (const Function &f : M)
    for (const User *u : f.users())
      if (const auto *cb = dyn_cast<CallBase>(u); cb && cb->getCalledFunction() == &f)
        for (const Function *r : getNamedClosureRoutines(f))
          add(r);

  // transitive solver of what the user code has
  DenseSet<const Value *> seenConst;
  std::function<void(const Value *)> visit = [&](const Value *v) {
    if (const auto *f = dyn_cast<Function>(v)) {
      add(f);
      return;
    }
    if (!isa<Constant>(v) || !seenConst.insert(v).second)
      return;
    if (const auto *gv = dyn_cast<GlobalVariable>(v)) {
      if (gv->hasInitializer())
        visit(gv->getInitializer());
      return;
    }
    for (const Use &op : cast<Constant>(v)->operands())
      visit(op.get());
  };
  while (!work.empty()) {
    const Function *f = work.pop_back_val();
    for (const Instruction &i : instructions(*f))
      for (const Use &op : i.operands())
        visit(op.get());
  }
}

void Andersen::intOrigin(const Value *v, IntOrigin &out, DenseSet<const Value *> &seen) const {
  if (out.unknown || !seen.insert(v).second)
    return;

  // at some point..we sort of just have to accept that this is too large to continue walking
  // but it's important to set unknown to true for soundness
  if (seen.size() > 256) {
    out.unknown = true;
    return;
  }

  if (isa<ConstantInt>(v) || isa<UndefValue>(v) || isa<ConstantPointerNull>(v))
    return;

  // handle aggregate of ints
  // because c++ mem ptrs are stored in something like:
  // constant { i64 ptrtoint (ptr @f to i64), i64 0}
  // ptrtoint and inttoptr are really becoming a bother
  if (const auto *agg = dyn_cast<ConstantAggregate>(v)) {
    for (const Use &u : agg->operands()) {
      intOrigin(u.get(), out, seen);
    }
    return;
  }

  if (isa<ConstantDataSequential>(v) || isa<ConstantAggregateZero>(v))
    return;

  if (const auto *ce = dyn_cast<ConstantExpr>(v)) {
    if (ce->getOpcode() == Instruction::PtrToInt) {
      out.ptrs.insert(ce->getOperand(0));
      return;
    }
    for (const Use &u : ce->operands())
      intOrigin(u.get(), out, seen);
    return;
  }

  if (const auto *p2i = dyn_cast<PtrToIntInst>(v)) {
    out.ptrs.insert(p2i->getOperand(0));
    return;
  }

  if (const auto *bo = dyn_cast<BinaryOperator>(v)) {
    intOrigin(bo->getOperand(0), out, seen);
    intOrigin(bo->getOperand(1), out, seen);
    return;
  }

  if (isa<ZExtInst>(v) || isa<SExtInst>(v) || isa<TruncInst>(v) || isa<FreezeInst>(v)) {
    intOrigin(cast<Instruction>(v)->getOperand(0), out, seen);
    return;
  }

  if (const auto *phi = dyn_cast<PHINode>(v)) {
    for (const Value *in : phi->incoming_values())
      intOrigin(in, out, seen);
    return;
  }

  if (const auto *sel = dyn_cast<SelectInst>(v)) {
    intOrigin(sel->getTrueValue(), out, seen);
    intOrigin(sel->getFalseValue(), out, seen);
    return;
  }

  if (const auto *arg = dyn_cast<Argument>(v)) {
    const Function *f = arg->getParent();
    if (f->hasAddressTaken() || !f->hasLocalLinkage()) {
      out.unknown = true;
      return;
    }
    for (const User *u : f->users()) {
      const auto *cb = dyn_cast<CallBase>(u);
      if (!cb || cb->getCalledFunction() != f || arg->getArgNo() >= cb->arg_size()) {
        out.unknown = true;
        return;
      }
      intOrigin(cb->getArgOperand(arg->getArgNo()), out, seen);
    }
    return;
  }
  out.unknown = true;
}

/*
 * Determines whether an int made by ptrtoint can reach some place not followed by origin flow
*/
bool Andersen::intMayEscape(const Value *v, DenseSet<const Value *> &seen, bool viaArith) const {
  if (!seen.insert(v).second)
    return false;

  if (seen.size() > 256)
    return true;

  bool trackBlobs = !(viaArith && _cell != AndersNodeFactory::InvalidIndex);

  for (const User *u : v->users()) {
    if (isa<ICmpInst>(u) || isa<IntToPtrInst>(u) || isa<SwitchInst>(u))
      continue;

    if (trackBlobs && isCarrier(v->getType())) {
      if (auto *st = dyn_cast<StoreInst>(u); st && st->getValueOperand() == v)
        continue;

      if (isa<ReturnInst>(u))
        continue;

      if (auto *cb = dyn_cast<CallBase>(u); cb && !cb->isInlineAsm()) {
        const Function *f = cb->getCalledFunction();
        bool tracked = true;

        for (size_t i=0; i < cb->arg_size() && tracked; i++) {
          if (cb->getArgOperand(i) == v) {
            if (f && f->isIntrinsic())
              tracked = f->getIntrinsicID() == Intrinsic::assume;
            else if (f && !f->isDeclaration())
              tracked = i < f->arg_size() && isCarrier(f->getArg(i)->getType());
          }
        }

        auto potential = llvm::find_if(cb->operands(), [&](const Use &x) {
          return x.get() == v;
        });

        if (cb->isCallee(&*potential))
          tracked = false;

        if (tracked)
          continue;
      }
    }

    if (auto *bo = dyn_cast<BinaryOperator>(u); bo && bo->getOpcode() == Instruction::Sub &&
      isAddr(bo->getOperand(0)) && isAddr(bo->getOperand(1))) {
      continue;
    }

    if (isa<BinaryOperator>(u) || isa<CastInst>(u) || isa<PHINode>(u) || isa<SelectInst>(u) ||
        isa<FreezeInst>(u)) {
      if (intMayEscape(u, seen, viaArith || isa<BinaryOperator>(u)))
        return true;
      continue;
    }

    if (const auto *cb = dyn_cast<CallBase>(u)) {
      const Function *f = cb->getCalledFunction();
      if (f && f->isIntrinsic() && f->getIntrinsicID() == Intrinsic::assume)
        continue;
      if (f && !f->isDeclaration() && !f->hasAddressTaken() && f->hasLocalLinkage()) {
        bool esc = false;
        for (unsigned i = 0; i < cb->arg_size() && !esc; i++)
          if (cb->getArgOperand(i) == v)
            esc = i >= f->arg_size() || intMayEscape(f->getArg(i), seen, viaArith);
        if (esc)
          return true;
        continue;
      }
    }
    return true;
  }

  return false;
}

/*
 * ABI-coerced pointers..consider the fact that (especially rust..) pass things like:
 * struct { int *p, long n; } to [2 x i64] on arm64 arch. So, now consider the fact of
 * (ptr, len) pair being described as an i128 or [2 x i64]...
 *
 * Thus, the ptr crosses the call as an int and is stored to the callee's stack and loaded back as a ptr.
 * ..at that point, the ptr is lost because of the fact it was considered an integer to begin with.
 *
 * A solution here is using a carrier (which is some type wide enough to be a ptr, arr, vec, etc)
 * ..and in that carrier, there is a "blob" which is basically the pointers.
*/
bool Andersen::isCarrier(const Type *t) const {
  unsigned pb = _layout->getPointerSizeInBits();
  
  if (t->isIntegerTy())
    return t->getIntegerBitWidth() >= pb;
  if (const auto *at = dyn_cast<ArrayType>(t))
    return isCarrier(at->getElementType());
  if (const auto *vt = dyn_cast<FixedVectorType>(t))
    return isCarrier(vt->getElementType());
  if (const auto *st = dyn_cast<StructType>(t)) {
    bool wide = false;
    for (const Type *e : st->elements()) {
      if (!e->isIntegerTy())
        return false;
      wide |= e->getIntegerBitWidth() >= pb;
    }
    return wide;
  }
  
  return false;
}

NodeIndex Andersen::retBlobOf(const Function *f) {
  auto [it, fresh] = _retBlobs.try_emplace(f, AndersNodeFactory::InvalidIndex);
  if (fresh)
    it->second = nodeFactory.createValueNode();
  return it->second;
}

void Andersen::addBlobLoad(NodeIndex blob, const Value *ptr, const Type *ty) {
  NodeIndex base = nodeFactory.getValueNodeFor(ptr);
  if (base == AndersNodeFactory::InvalidIndex)
    return;

  uint64_t size = _layout->getTypeStoreSize(const_cast<Type *>(ty));
  uint64_t step = _layout->getPointerSize();

  for (uint64_t k = 0; k + step <= size; k += step) {
    NodeIndex at = base;
    if (k) {
      at = nodeFactory.createValueNode();
      constraints.emplace_back(AndersConstraint::GEP, at, base, int64_t(k), 0);
    }
    constraints.emplace_back(AndersConstraint::LOAD, blob, at);
  }
}

void Andersen::addBlobStore(const Value *ptr, const Value *v) {
  NodeIndex base = nodeFactory.getValueNodeFor(ptr);
  if (base == AndersNodeFactory::InvalidIndex)
    return;

  NodeIndex blob = blobOf(v);
  uint64_t size = _layout->getTypeStoreSize(v->getType());
  uint64_t step = _layout->getPointerSize();
  
  for (uint64_t k = 0; k + step <= size; k += step) {
    NodeIndex at = base;
    if (k) {
      at = nodeFactory.createValueNode();
      constraints.emplace_back(AndersConstraint::GEP, at, base, int64_t(k), 0);
    }
    constraints.emplace_back(AndersConstraint::STORE, at, blob);
  }
}

NodeIndex Andersen::blobOf(const Value *v) {
  if (auto it = _blobs.find(v); it != _blobs.end())
    return it->second;
  NodeIndex n = nodeFactory.createValueNode();
  _blobs[v] = n;

  const auto from = [&](const Value *op) {
    if (isCarrier(op->getType()))
      constraints.emplace_back(AndersConstraint::COPY, n, blobOf(op));
  };

  if (isa<Constant>(v)) {
    // const int holds ptr only through ptrtoint
    // which fortunately for us, is a const expr.
    IntOrigin o;
    DenseSet<const Value *> seen;
    intOrigin(v, o, seen);
    for (const Value *p : o.ptrs) {
      NodeIndex src = nodeFactory.getValueNodeFor(p);
      if (src != AndersNodeFactory::InvalidIndex)
        constraints.emplace_back(AndersConstraint::COPY, n, src);
    }
    return n;
  }
  if (const auto *li = dyn_cast<LoadInst>(v)) {
    addBlobLoad(n, li->getPointerOperand(), li->getType());
    return n;
  }
  if (const auto *rmw = dyn_cast<AtomicRMWInst>(v)) {
    addBlobLoad(n, rmw->getPointerOperand(), rmw->getType());
    return n;
  }
  if (const auto *p2i = dyn_cast<PtrToIntInst>(v)) {
    NodeIndex src = nodeFactory.getValueNodeFor(p2i->getOperand(0));
    if (src != AndersNodeFactory::InvalidIndex)
      constraints.emplace_back(AndersConstraint::COPY, n, src);
    return n;
  }
  if (const auto *ev = dyn_cast<ExtractValueInst>(v)) {
    // cmpxchg's old val is a load
    if (const auto *cx = dyn_cast<AtomicCmpXchgInst>(ev->getAggregateOperand())) {
      addBlobLoad(n, cx->getPointerOperand(), cx->getCompareOperand()->getType());
      return n;
    }
    from(ev->getAggregateOperand());
    return n;
  }
  if (isa<BinaryOperator>(v) && _cell != AndersNodeFactory::InvalidIndex)
    return n;
  if (isa<BinaryOperator>(v) || isa<CastInst>(v) || isa<FreezeInst>(v) || isa<PHINode>(v) ||
      isa<SelectInst>(v) || isa<InsertValueInst>(v) || isa<ExtractElementInst>(v) ||
      isa<InsertElementInst>(v) || isa<ShuffleVectorInst>(v)) {
    for (const Use &op : cast<User>(v)->operands())
      from(op.get());
    return n;
  }
  return n;
}

uint32_t Andersen::getGEPArrayId(const StepArray &a) {
  if (!a.known())
    return ~0u;
  _gepArrays.push_back({a.start, a.end, a.elem});
  return uint32_t(_gepArrays.size() - 1);
}
