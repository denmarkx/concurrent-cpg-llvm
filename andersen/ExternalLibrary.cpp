#include "Andersen.h"
#include "Constraint.h"
#include "NodeFactory.h"
#include "NodeMapUtil.h"

#include "program/OperationKey.h"
#include "program/OperationSummary.h"

#include "llvm/ADT/STLExtras.h"
#include "llvm/IR/Attributes.h"
#include "llvm/IR/DataLayout.h"
#include "llvm/IR/InstrTypes.h"

#include <cstring>
#include <iterator>

using namespace llvm;

static const char *noopFuncs[] = {
    "log", "log10", "exp", "exp2", "exp10", "strcmp", "strncmp", "strlen",
    "strnlen", "strcasecmp", "strncasecmp", "atoi", "atof", "atol", "atoll",
    "remove", "unlink", "rename", "memcmp", "bcmp", "free", "execl", "execlp",
    "execle", "execv", "execvp", "chmod", "puts", "write", "open", "creat",
    "truncate", "chdir", "mkdir", "rmdir", "read", "pipe", "wait", "time",
    "stat", "fstat", "lstat", "fflush", "feof", "fileno", "clearerr",
    "rewind", "ftell", "ferror", "fgetc", "_IO_getc", "getc", "fwrite",
    "fread", "ungetc", "fputc", "fputs", "putc", "_IO_putc", "fseek",
    "fgetpos", "fsetpos", "printf", "fprintf", "sprintf", "snprintf",
    "vprintf", "vfprintf", "vsprintf", "vsnprintf", "scanf", "fscanf",
    "sscanf", "__assert_fail", "modf", "putchar", "isalnum", "isalpha",
    "isascii", "isatty", "isblank", "iscntrl", "isdigit", "isgraph", "islower",
    "isprint", "ispunct", "isspace", "isupper", "iswalnum", "iswalpha",
    "iswctype", "iswdigit", "iswlower", "iswspace", "iswprint", "iswupper",
    "sin", "cos", "sinf", "cosf", "asin", "acos", "tan", "atan", "fabs",
    "pow", "floor", "ceil", "sqrt", "sqrtf", "hypot", "random", "tolower",
    "toupper", "towlower", "towupper", "system", "clock", "exit", "_exit",
    "abort", "gettimeofday", "settimeofday", "sleep", "usleep", "strspn",
    "strcspn", "strftime", "pclose", "rand", "rand_r", "srand", "seed48",
    "drand48", "lrand48", "srand48", "__isoc99_sscanf", "__isoc99_fscanf",
    "__isoc99_scanf", "fclose", "close", "perror", "abs", "labs", "difftime",
    "setbuf", "setvbuf", "_ZdlPv", "_ZdaPv", "_ZdlPvm", "_ZdaPvm", // delete, delete[]
    "fesetround", "fegetround", "fetestexcept", "feraiseexcept",
    "feclearexcept", "setrlimit", "getrlimit", nullptr};

static const char *mallocFuncs[] = {"malloc",
                                    "valloc",
                                    "pvalloc",
                                    "calloc",
                                    "aligned_alloc",
                                    "memalign",
                                    "posix_memalign",
                                    "_Znwj",
                                    "_ZnwjRKSt9nothrow_t",
                                    "_Znwm",
                                    "_ZnwmRKSt9nothrow_t",
                                    "_ZnwmSt11align_val_t",
                                    "_Znaj",
                                    "_ZnajRKSt9nothrow_t",
                                    "_Znam",
                                    "_ZnamRKSt9nothrow_t",
                                    "_ZnamSt11align_val_t",
                                    "strdup",
                                    "strndup",
                                    "fopen",
                                    "fdopen",
                                    "popen",
                                    "tmpfile",
                                    "opendir",
                                    nullptr};

static const char *reallocFuncs[] = {"realloc", "reallocf", "reallocarray", nullptr};

static const char *retArg0Funcs[] = {
    "fgets",   "gets",    "stpcpy",  "stpncpy", "strcat",  "strchr",
    "strchrnul", "strcpy", "strncat", "strncpy", "strpbrk", "strptime",
    "strrchr", "strstr",  "strcasestr", "index", "rindex", "memchr",
    "memrchr", "rawmemchr", "memmem", "memset", nullptr};

static const char *retArg2Funcs[] = {"freopen", nullptr};

static const char *memcpyFuncs[] = {"memcpy", "memmove", "mempcpy", "memccpy",
                                    "bcopy", nullptr};

static const char *convertFuncs[] = {"strtod",  "strtof",   "strtold",
                                     "strtol",  "strtoll",  "strtoul",
                                     "strtoull", "strtoimax", "strtoumax",
                                     nullptr};

static bool lookupName(const char *table[], const char *str) {
  for (unsigned i = 0; table[i] != nullptr; ++i) {
    if (strcmp(table[i], str) == 0)
      return true;
  }
  return false;
}

static bool typeContainsPointer(const Type *t) {
  if (t->isPtrOrPtrVectorTy()) return true;
  if (t->isArrayTy()) return typeContainsPointer(t->getArrayElementType());
  if (t->isStructTy())
    for (unsigned i = 0; i < t->getStructNumElements(); ++i)
      if (typeContainsPointer(t->getStructElementType(i))) return true;
  return false;
}

// note: base here refers to a super obj
static std::optional<int64_t> getBaseOffset(const Module &m, StringRef derived, StringRef base) {
  if (derived == base)
    return 0;
  
  auto isNamed = [](const Type *t, StringRef cls) {
    const auto *st = dyn_cast<StructType>(t);
    if (!st || !st->hasName())
      return false;
    StringRef n = st->getName();
    n.consume_back(".base");
    return n == ("struct." + cls).str() || n == ("class." + cls).str();
  };

  std::function<std::optional<int64_t>(const StructType *)> find = [&](const StructType *st) -> std::optional<int64_t> {
    const StructLayout *sl = m.getDataLayout().getStructLayout(const_cast<StructType *>(st));
    for (unsigned k = 0; k < st->getNumElements(); k++) {
      const Type *e = st->getElementType(k);
      if (isNamed(e, base))
        return int64_t(sl->getElementOffset(k));
      if (const auto *es = dyn_cast<StructType>(e); es && !es->isOpaque())
        if (std::optional<int64_t> in = find(es))
          return int64_t(sl->getElementOffset(k)) + *in;
    }
    return std::nullopt;
  };

  for (const StructType *st : m.getIdentifiedStructTypes())
    if (isNamed(st, derived) && !st->getName().ends_with(".base") && !st->isOpaque())
      return find(st);
  return std::nullopt;
}

static std::optional<std::pair<uint64_t, int64_t>> getMemberPtrWords(const Value *memPtr) {
  const Value *base = memPtr->stripPointerCasts();

  std::optional<std::pair<uint64_t, int64_t>> words;

  for (const User *u : base->users())
    if (const auto *st = dyn_cast<StoreInst>(u); st && st->getPointerOperand() == base)
      if (const auto *cs = dyn_cast<ConstantStruct>(st->getValueOperand()); cs && cs->getNumOperands() == 2)
        if (const auto *adj = dyn_cast<ConstantInt>(cs->getOperand(1))) {
          uint64_t ptr = 0;
          if (const auto *ci = dyn_cast<ConstantInt>(cs->getOperand(0)))
            ptr = ci->getZExtValue();
          words = {ptr, adj->getSExtValue()};
        }

  return words;
}

bool Andersen::isKnownExternal(StringRef name) {
  const char *n = name.data();
  return lookupName(noopFuncs, n) || lookupName(mallocFuncs, n) ||
         lookupName(reallocFuncs, n) || lookupName(retArg0Funcs, n) ||
         lookupName(retArg2Funcs, n) || lookupName(memcpyFuncs, n) ||
         lookupName(convertFuncs, n);
}

static constexpr uint64_t CopyMax = 1024;

void Andersen::addMemcpyConstraint(NodeIndex dst, NodeIndex src, std::optional<uint64_t> len) {
  const uint64_t ptrSize = _layout ? _layout->getPointerSize() : 8;

  // we make an attempt to do this at its own site instead of continuously propagating.
  // the continuous approach made larger things like libgit2 run out of memory on test machine
  if (len && *len / ptrSize < CopyMax) {
    for (uint64_t k=0; k + ptrSize <= *len; k+= ptrSize) {
      NodeIndex s = src;
      NodeIndex d = dst;
      if (k) {
        s = nodeFactory.createValueNode();
        d = nodeFactory.createValueNode();
        constraints.emplace_back(AndersConstraint::GEP, s, src, int64_t(k), 0);
        constraints.emplace_back(AndersConstraint::GEP, d, dst, int64_t(k), 0);
      }

      NodeIndex t = nodeFactory.createValueNode();
      constraints.emplace_back(AndersConstraint::LOAD, t, s);
      constraints.emplace_back(AndersConstraint::STORE, d, t);
    }
    return;
  }

  NodeIndex s = nodeFactory.createValueNode();
  NodeIndex d = nodeFactory.createValueNode();
  NodeIndex t = nodeFactory.createValueNode();

  if (_collectingAt) {
    _copySteps[s] = _collectingAt;
    _copySteps[d] = _collectingAt;
  }

  constraints.emplace_back(AndersConstraint::GEP, s, src, 0, 1);
  constraints.emplace_back(AndersConstraint::GEP, d, dst, 0, 1);
  constraints.emplace_back(AndersConstraint::LOAD, t, s);
  constraints.emplace_back(AndersConstraint::STORE, d, t);
}

// This function identifies if the external callsite is a library function call,
// and add constraint correspondingly If this is a call to a "known" function,
// add the constraints and return true. If this is a call to an unknown
// function, return false.
bool Andersen::addConstraintForExternalLibrary(const CallBase *cs, const Function *f) {
  assert(f != nullptr && "called function is nullptr!");
  assert((f->isDeclaration() || f->isIntrinsic()) &&
         "Not an external function!");

  StringRef name = f->getName();
  const char *n = name.data();
  NodeIndex retIndex = typeContainsPointer(cs->getType())
                           ? nodeFactory.getValueNodeFor(cs)
                           : AndersNodeFactory::InvalidIndex;

  const auto argNode = [&](unsigned i) {
    if (i >= cs->arg_size() || !typeContainsPointer(cs->getArgOperand(i)->getType()))
      return AndersNodeFactory::InvalidIndex;
    return nodeFactory.getValueNodeFor(cs->getArgOperand(i));
  };

  // These functions don't induce any points-to constraints
  if (lookupName(noopFuncs, n))
    return true;

  // llvm.threadlocal.localaddress
  if (name.starts_with("llvm.threadlocal.address")) {
    NodeIndex arg0 = argNode(0);
    if (retIndex != AndersNodeFactory::InvalidIndex && arg0 != AndersNodeFactory::InvalidIndex)
      constraints.emplace_back(AndersConstraint::COPY, retIndex, arg0);
    return true;
  }

  // handle allockind("alloc") annotations or realloc.
  AllocFnKind kind = f->getAttributes().getAllocKind();
  bool isReallocLike = lookupName(reallocFuncs, n) ||
                       (kind & AllocFnKind::Realloc) != AllocFnKind::Unknown;
  if (lookupName(mallocFuncs, n) || isReallocLike ||
      (kind & AllocFnKind::Alloc) != AllocFnKind::Unknown ||
      (_primitives && _primitives->isAllocator(*f))) {
    NodeIndex objIndex = nodeFactory.getObjectForCall(cs);
    if (name == "posix_memalign") {
      NodeIndex outIndex = argNode(0);
      NodeIndex newPtr = nodeFactory.createValueNode();
      constraints.emplace_back(AndersConstraint::ADDR_OF, newPtr, objIndex);
      if (outIndex != AndersNodeFactory::InvalidIndex)
        constraints.emplace_back(AndersConstraint::STORE, outIndex, newPtr);
      return true;
    }
    if (retIndex == AndersNodeFactory::InvalidIndex)
      return true;
    constraints.emplace_back(AndersConstraint::ADDR_OF, retIndex, objIndex);

    if (isReallocLike) {
      unsigned oldArg = 0;
      for (unsigned i = 0; i < cs->arg_size(); ++i)
        if (cs->paramHasAttr(i, Attribute::AllocatedPointer))
          oldArg = i;
      NodeIndex oldIndex = argNode(oldArg);
      if (oldIndex != AndersNodeFactory::InvalidIndex) {
        constraints.emplace_back(AndersConstraint::COPY, retIndex, oldIndex);
      }
    }
    return true;
  }

  if (lookupName(retArg0Funcs, n)) {
    NodeIndex arg0Index = argNode(0);
    if (retIndex != AndersNodeFactory::InvalidIndex && arg0Index != AndersNodeFactory::InvalidIndex)
      constraints.emplace_back(AndersConstraint::COPY, retIndex, arg0Index);
    return true;
  }

  if (lookupName(retArg2Funcs, n)) {
    NodeIndex arg2Index = argNode(2);
    if (retIndex != AndersNodeFactory::InvalidIndex && arg2Index != AndersNodeFactory::InvalidIndex)
      constraints.emplace_back(AndersConstraint::COPY, retIndex, arg2Index);
    return true;
  }

  bool isBcopy = name == "bcopy";
  if (lookupName(memcpyFuncs, n) || name.starts_with("llvm.memcpy") ||
      name.starts_with("llvm.memmove")) {

    NodeIndex dstIndex = argNode(isBcopy ? 1 : 0);
    NodeIndex srcIndex = argNode(isBcopy ? 0 : 1);
    if (dstIndex == AndersNodeFactory::InvalidIndex || srcIndex == AndersNodeFactory::InvalidIndex)
      return true;

    unsigned lenArg = name == "memccpy" ? 3 : 2;
    std::optional<uint64_t> len;
    if (lenArg < cs->arg_size())
      if (const ConstantInt *bytes = dyn_cast<ConstantInt>(cs->getArgOperand(lenArg)))
        len = bytes->getZExtValue();
    addMemcpyConstraint(dstIndex, srcIndex, len);

    // Don't forget the return value
    if (retIndex != AndersNodeFactory::InvalidIndex) {
      if (name == "mempcpy" || name == "memccpy")
        constraints.emplace_back(AndersConstraint::GEP, retIndex, dstIndex,
                                 name == "mempcpy" && len ? int64_t(*len) : 0,
                                 name == "mempcpy" && len ? 0 : 1);
      else
        constraints.emplace_back(AndersConstraint::COPY, retIndex, dstIndex);
    }
    return true;
  }

  if (lookupName(convertFuncs, n)) {
    NodeIndex arg0Index = argNode(0), arg1Index = argNode(1);
    if (arg0Index != AndersNodeFactory::InvalidIndex && arg1Index != AndersNodeFactory::InvalidIndex &&
        !isa<ConstantPointerNull>(cs->getArgOperand(1)))
      constraints.emplace_back(AndersConstraint::STORE, arg1Index, arg0Index);
    return true;
  }

  if (f->isIntrinsic()) return true;
  return false;
}

bool Andersen::addConstraintForPrimitive(const CallBase *cs, const Function *f) {
  if (!_primitives) {
    return false;
  }

  const Operation *p = _primitives->lookup(*f);
  if (!p)
    return false;

  if (_primitives->lookup(*cs->getFunction()))
    return true;

  switch(p->event) {
    case Event::THREAD_SPAWN:
    case Event::CALLS:
    case Event::ONCE: {
      unsigned int idx = spawnSites.size();
      SpawnSite site{cs, p, AndersNodeFactory::InvalidIndex, {}, {}};

      // arguments after a callable are forwarded by ref and bind by callable's kind
      // f(args) is just normal arg -> param map
      // f.method()(args) obj itself is self, rest is maps to params
      // (obj->*f)(...) same as above
      const std::optional<ArgRef> &entryRole = (*p)[Role::ENTRY];
      CallableType kind = entryRole && entryRole->invoke ? getCallableType(cs, *p, *f) : CallableType::NONE;
      if (kind != CallableType::NONE) {
        unsigned firstParam = 0;
        if (kind == CallableType::OBJECT) {
          NodeIndex self = argumentNode(cs, {entryRole->index});
          if (self != AndersNodeFactory::InvalidIndex)
            site.args.push_back({self, 0});
          firstParam = 1;
        }

        for (unsigned int a = entryRole->index + 1; a < cs->arg_size(); a++) {
          NodeIndex n = argumentNode(cs, {uint8_t(a), 0});
          if (n != AndersNodeFactory::InvalidIndex)
            site.args.push_back({n, firstParam + a - entryRole->index - 1});
        }
        site.data = site.args.empty() ? AndersNodeFactory::InvalidIndex : site.args[0].first;
      }

      // arg idx -> formal arg; every following arg to the following param
      else if (const std::optional<ArgRef> &d = (*p)[Role::DATA]) {
        unsigned int last = d->rest ? cs->arg_size() - 1 : d->index;
        for (unsigned int a=d->index; a <= last && a < cs->arg_size(); a++) {
          ArgRef r = *d;
          r.index = uint8_t(a);
          NodeIndex n = argumentNode(cs, r);
          if (n != AndersNodeFactory::InvalidIndex)
            site.args.push_back({n, unsigned(d->param + (a - d->index))});
        }
        site.data = site.args.empty() ? AndersNodeFactory::InvalidIndex : site.args[0].first;
      }

      // the handle of a spawn that returns it.
      const std::optional<ArgRef> &h = (*p)[Role::HANDLE_OUT];
      if ((h && h->index == 0xff)) {
        NodeIndex obj = nodeFactory.createObjectNode(cs);
        handleObjs[cs] = obj;
        if (typeContainsPointer(cs->getType())) {
          NodeIndex ret = nodeFactory.getValueNodeFor(cs);
          if (ret != AndersNodeFactory::InvalidIndex)
            constraints.emplace_back(AndersConstraint::ADDR_OF, ret, obj);
        }
      }
      spawnSites.push_back(site);

      if (kind == CallableType::MEMBER) {
        // non-virtual
        NodeIndex entry = argumentNode(cs, {entryRole->index, 0});
        std::optional<std::pair<uint64_t, int64_t>> words = getMemberPtrWords(cs->getArgOperand(entryRole->index));
        std::string generic = p->fromWrapper ? p->generic : _primitives->match(*f).generic;
        StringRef cls = StringRef(generic).split("::*").first.rsplit('(').second;

        // std::thread::thread<void (x::*)(), y*, void>
        std::string dem = llvm::demangle(f->getName().str());
        StringRef objCls = StringRef(dem).split("::*").second.split(", ").second.split('*').first.trim();

        if (objCls.contains('(') || objCls.contains('<') || objCls.contains(' '))
          objCls = "";

        std::optional<int64_t> conv = objCls.empty() ? std::optional<int64_t>(0) : getBaseOffset(*cs->getModule(), objCls, cls);
        if (!conv)
          llvm::errs() << cls << " in " << objCls << "\n";

        int64_t shift = (words ? words->second : 0) + conv.value_or(0);
        if (SpawnSite &ss = spawnSites[idx]; shift != 0 && !ss.args.empty() && ss.args[0].second == 0) {
          NodeIndex adjusted = nodeFactory.createValueNode();
          constraints.emplace_back(AndersConstraint::GEP, adjusted, ss.args[0].first, shift, 0);
          if (ss.data == ss.args[0].first)
            ss.data = adjusted;
          ss.args[0].first = adjusted;
        }

        if (entry != AndersNodeFactory::InvalidIndex)
          addDeferredCall(entry, {DeferredCall::Spawn, cs, idx});

        SmallVector<const Function*, 4> targets = getVirtualTargets(cs->getArgOperand(entryRole->index), cls);
        for (const Function *g : targets)
          bindSpawnRoutine(idx, g);
      }
      else if (kind == CallableType::FUNCTION) {
        // A function reference is the function itself; a function pointer variable
        // is passed by reference, so the function is the pointer stored there.
        for (std::optional<uint32_t> deref : {std::optional<uint32_t>(), std::optional<uint32_t>(0)}) {
          ArgRef r{entryRole->index, deref};
          NodeIndex entry = argumentNode(cs, r);
          if (entry != AndersNodeFactory::InvalidIndex)
            addDeferredCall(entry, {DeferredCall::Spawn, cs, idx});
        }
      }
      else if (const std::optional<ArgRef> &e = (*p)[Role::ENTRY]) {
        // rust closures are bound by type name as far as i'm aware.
        bool named = false;
        for (const Function *g : getNamedClosureRoutines(*f)) {
          bindSpawnRoutine(idx, g);
          named = true;
        }

        if (!named) {
          NodeIndex entry = argumentNode(cs, {e->index, e->deref});
          if (entry != AndersNodeFactory::InvalidIndex)
            addDeferredCall(entry, {DeferredCall::Spawn, cs, idx});
        }
      }

      return true;
      break;
    }
    // some joins can receive a routine's return (ie: second arg of pthread_join)
    case Event::THREAD_JOIN: {
      if (const std::optional<ArgRef> &v = (*p)[Role::RETVAL_OUT]) {
        NodeIndex out = argumentNode(cs, {v->index, v->deref});
        if (out != AndersNodeFactory::InvalidIndex) {
          _joinRetvals.push_back(out);
          for (NodeIndex ret : _routineRets)
            addConstraint(AndersConstraint::STORE, out, ret);
        }
      }
      return true;
    }
    case Event::THREAD_EXIT: {
      if (const std::optional<ArgRef> &v = (*p)[Role::VALUE]) {
        NodeIndex val = argumentNode(cs, {v->index, v->deref});
        if (val != AndersNodeFactory::InvalidIndex) {
          _routineRets.push_back(val);
          for (NodeIndex o : _joinRetvals)
            addConstraint(AndersConstraint::STORE, o, val);
        }
      }
    default:
      return true;
  }
  }
}

void Andersen::bindSpawnRoutine(unsigned idx, const Function *routine) {
  if (llvm::is_contained(spawnSites[idx].routines, routine))
    return;

  spawnSites[idx].routines.push_back(routine);
  if (routine->isDeclaration())
    return;

  for (auto [data, formal] : spawnSites[idx].args) {
    if (formal < routine->arg_size() && typeContainsPointer(routine->getArg(formal)->getType()))
        addConstraint(AndersConstraint::COPY, nodeFactory.getValueNodeFor(routine->getArg(formal)), data);
  }

  NodeIndex retIdx = nodeFactory.getReturnNodeFor(routine);
  if (retIdx != AndersNodeFactory::InvalidIndex) {
    _routineRets.push_back(retIdx);
    for (NodeIndex out : _joinRetvals)
      addConstraint(AndersConstraint::STORE, out, retIdx);
  }
}

NodeIndex Andersen::argumentNode(const CallBase *cs, ArgRef ref) {
  if (ref.index >= cs->arg_size() || !typeContainsPointer(cs->getArgOperand(ref.index)->getType()))
    return AndersNodeFactory::InvalidIndex;

  NodeIndex argIndex = nodeFactory.getValueNodeFor(cs->getArgOperand(ref.index));
  if (!ref.deref || argIndex == AndersNodeFactory::InvalidIndex)
    return argIndex;

  NodeIndex fieldPtr = nodeFactory.createValueNode();
  constraints.emplace_back(AndersConstraint::GEP, fieldPtr, argIndex, int64_t(*ref.deref), 0);

  NodeIndex loaded = nodeFactory.createValueNode();
  constraints.emplace_back(AndersConstraint::LOAD, loaded, fieldPtr);
  return loaded;
}

NodeIndex Andersen::storedThroughNode(const CallBase *cs, ArgRef ref) {
  NodeIndex target = argumentNode(cs, {ref.index, std::nullopt});

  if (target == AndersNodeFactory::InvalidIndex)
    return target;
  
  if (ref.deref) {
    NodeIndex fieldPtr = nodeFactory.createValueNode();
    constraints.emplace_back(AndersConstraint::GEP, fieldPtr, target, int64_t(*ref.deref), 0);
    NodeIndex loaded = nodeFactory.createValueNode();
    constraints.emplace_back(AndersConstraint::LOAD, loaded, fieldPtr);
    target = loaded;
  }
  
  NodeIndex value = nodeFactory.createValueNode();
  constraints.emplace_back(AndersConstraint::STORE, target, value);
  return value;
}

Andersen::CallableType Andersen::getCallableType(const llvm::CallBase *cs, const Operation &p, const llvm::Function &callee) const {
  const std::optional<ArgRef> &e = p[Role::ENTRY];
  if (!e || e->index >= cs->arg_size())
    return CallableType::NONE;

  std::string generic = p.fromWrapper ? p.generic : _primitives->match(callee).generic;

  if (generic.find("::*") != std::string::npos)
    return CallableType::MEMBER;

  if (isa<Function>(cs->getArgOperand(e->index)->stripPointerCasts()) ||
      generic.find("(*") != std::string::npos || generic.find("(&)") != std::string::npos)
    return CallableType::FUNCTION;
  return CallableType::OBJECT;
}

// functions a virtual mem ptr can call (1st word is 1 + byte offset of vtable slot)
// i will say this is incredibly hacky. still looking for if there is a better way to do this
static bool doesRTTIDF(const Constant *ti, StringRef cls, SmallPtrSetImpl<const Constant*> &seen) {
  if (!ti || !seen.insert(ti).second)
    return false;
  if (const auto *gv = dyn_cast<GlobalVariable>(ti)) {
    if (llvm::demangle(gv->getName().str()) == ("typeinfo for " + cls).str())
      return true;
    return gv->hasInitializer() && doesRTTIDF(gv->getInitializer(), cls, seen);
  }

  // first op migiht be type info
  if (isa<ConstantAggregate>(ti) || isa<ConstantExpr>(ti))
    for (const Use &op : ti->operands())
      if (const auto *c = dyn_cast<Constant>(op.get()))
        if (const auto *g = dyn_cast<GlobalVariable>(c->stripPointerCasts()); !g || g->getName().starts_with("_ZTI") ||
            isa<ConstantAggregate>(c))
          if (doesRTTIDF(g ? cast<Constant>(g) : c, cls, seen))
            return true;
  return false;
}

// sort of cxx only but i cant imagine rust has a problem like this given
// how it manages struct derivation
llvm::SmallVector<const llvm::Function*, 4> Andersen::getVirtualTargets(const llvm::Value *memPtr, llvm::StringRef cls) const {
  SmallVector<const Function*, 4> out;
  const Value *base = memPtr->stripPointerCasts();
  std::optional<std::pair<uint64_t, int64_t>> words = getMemberPtrWords(memPtr);
  if (!words || !(words->first & 1) || !isa<Instruction>(base))
    return out;
  std::optional<uint64_t> word = words->first;

  const Module &m = *cast<Instruction>(base)->getModule();
  uint64_t ptr = m.getDataLayout().getPointerSize();
  uint64_t slot = (*word - 1) / ptr + 2;

  bool rtti = llvm::any_of(m.globals(), [](const GlobalVariable &g) { return g.getName().starts_with("_ZTI"); });
  for (const GlobalVariable &gv : m.globals()) {
    if (!gv.getName().starts_with("_ZTV") || !gv.hasInitializer())
      continue;

    // constant structs usually for multi inheritance
    const auto *init = dyn_cast<ConstantStruct>(gv.getInitializer());
    if (!init)
      continue;
    for (const Use &table : init->operands()) {
      const auto *arr = dyn_cast<ConstantArray>(table.get());
      if (!arr || slot >= arr->getNumOperands())
        continue;
      SmallPtrSet<const Constant *, 8> seen;
      if (rtti && !doesRTTIDF(cast<Constant>(arr->getOperand(1)->stripPointerCasts()), cls, seen))
        continue;
      if (const auto *g = dyn_cast<Function>(arr->getOperand(slot)->stripPointerCasts()))
        if (!llvm::is_contained(out, g))
          out.push_back(g);
    }
  }
  return out;
}

static const Value *stripRet(const Value *v) {
  return v->stripPointerCasts();
}

bool Andersen::isAllocCallee(const CallBase &cs, int *reallocArg) const {
  *reallocArg = -1;
  const Value *callee = cs.getCalledOperand()->stripPointerCasts();
  const Function *f = dyn_cast<Function>(callee);

  // a fn pointer in a global initialized with an allocator
  if (!f)
    if (auto *ld = dyn_cast<LoadInst>(callee))
      if (auto *g = dyn_cast<GlobalVariable>(ld->getPointerOperand()->stripPointerCasts()))
        if (g->hasInitializer())
          f = dyn_cast<Function>(g->getInitializer()->stripPointerCasts());

  // an fn ptr in an allocator table  
  if (!f)
    if (auto *ld = dyn_cast<LoadInst>(callee)) {
      auto it = _hookTargets.find(cellKey(ld->getPointerOperand()));
      if (it == _hookTargets.end() || it->second.empty())
        return false;
      for (const Function *t : it->second)
        if (!t || (!_allocWrappers.count(t) && !(t->isDeclaration() && lookupName(mallocFuncs, t->getName().str().c_str()))))
          return false;
      return true;
    }
  if (!f)
    return false;
  if (auto w = _allocWrappers.find(f); w != _allocWrappers.end()) {
    if (w->second >= 0 && unsigned(w->second) < cs.arg_size())
      if (auto *a = dyn_cast<Argument>(cs.getArgOperand(w->second)->stripPointerCasts()))
        *reallocArg = a->getArgNo();
    return true;
  }
  if (!f->isDeclaration())
    return _primitives && _primitives->isAllocator(*f);
  StringRef n = f->getName();
  bool realloc = lookupName(reallocFuncs, n.str().c_str());
  if (realloc && cs.arg_size() > 0)
    if (auto *a = dyn_cast<Argument>(cs.getArgOperand(0)->stripPointerCasts()))
      *reallocArg = a->getArgNo();
  return realloc || (lookupName(mallocFuncs, n.str().c_str()) && n != "posix_memalign") ||
         (_primitives && _primitives->isAllocator(*f));
}

std::pair<const Value *, int64_t> Andersen::cellKey(const Value *p) const {
  const DataLayout &dl = *_layout;
  APInt off(dl.getIndexTypeSizeInBits(p->getType()), 0);
  const Value *base = p->stripAndAccumulateConstantOffsets(dl, off, true);
  return {base, off.getSExtValue()};
}

void Andersen::computeAllocWrappers(const Module &M) {
  for (const Function &f : M)
    for (const BasicBlock &b : f)
      for (const Instruction &i : b)
        if (auto *st = dyn_cast<StoreInst>(&i))
          if (st->getValueOperand()->getType()->isPointerTy()) {
            auto k = cellKey(st->getPointerOperand());
            if (!isa<GlobalVariable>(k.first))
              continue;
            const Value *v = st->getValueOperand()->stripPointerCasts();
            if (isa<ConstantPointerNull>(v))
              continue;
            _hookTargets[k].push_back(dyn_cast<Function>(v));
          }

  // recursively check if this has no mem effects and is just a wrapper
  // if there's some odd reason why any actual code would exceed a depth of 4, then
  // an alternative is just to write this in an iterative solution
  std::function<bool(const Value *, unsigned)> harmless = [&](const Value *v, unsigned depth) {
    if (depth > 4)
      return false;
    for (const User *u : v->users()) {
      if (isa<ReturnInst>(u) || isa<ICmpInst>(u))
        continue;
      if (isa<CastInst>(u) || isa<PHINode>(u) || isa<SelectInst>(u)) {
        if (!harmless(u, depth + 1))
          return false;
        continue;
      }
      if (auto *gep = dyn_cast<GetElementPtrInst>(u); gep && gep->getPointerOperand() == v) {
        if (!harmless(u, depth + 1))
          return false;
        continue;
      }
      if (auto *st = dyn_cast<StoreInst>(u)) {
        if (st->getValueOperand() == v || typeContainsPointer(st->getValueOperand()->getType()))
          return false;
        continue;
      }
      if (auto *cb = dyn_cast<CallBase>(u)) {
        const Function *g = cb->getCalledFunction();
        if (g && g->isDeclaration() && !g->isIntrinsic() && !cb->isCallee(&*cb->op_begin()) &&
            !lookupName(mallocFuncs, g->getName().str().c_str()))
          continue;
        if (g && g->isIntrinsic() && (g->getName().starts_with("llvm.lifetime") || g->getName().starts_with("llvm.dbg")))
          continue;
        return false;
      }
      return false;
    }
    return true;
  };

  bool changed = true;
  while (changed) {
    changed = false;
    for (const Function &f : M) {
      if (f.isDeclaration() || _allocWrappers.count(&f) || !f.getReturnType()->isPointerTy())
        continue;
      int param = -1;
      bool ok = true, any = false;
      for (const BasicBlock &b : f) {
        auto *ret = dyn_cast<ReturnInst>(b.getTerminator());
        if (!ret || !ok)
          continue;

        // unfortunately this isn't so simple
        // because we cant assume that ret is just one value  
        SmallVector<const Value *, 4> work{ret->getReturnValue()};
        SmallPtrSet<const Value *, 8> seen;
        while (!work.empty() && ok) {
          const Value *v = stripRet(work.pop_back_val());
          if (!v || !seen.insert(v).second || isa<ConstantPointerNull>(v))
            continue;
          if (auto *phi = dyn_cast<PHINode>(v)) {
            for (const Value *in : phi->incoming_values()) work.push_back(in);
            continue;
          }
          if (auto *sel = dyn_cast<SelectInst>(v)) {
            work.push_back(sel->getTrueValue());
            work.push_back(sel->getFalseValue());
            continue;
          }
          auto *cb = dyn_cast<CallBase>(v);
          int r = -1;
          if (!cb || !isAllocCallee(*cb, &r) || !harmless(cb, 0)) {
            ok = false;
            break;
          }
          if (r >= 0)
            param = r;
          any = true;
        }
      }
      if (ok && any) {
        _allocWrappers[&f] = param;
        changed = true;
      }
    }
  }
}
