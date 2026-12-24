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

bool Andersen::isKnownExternal(StringRef name) {
  const char *n = name.data();
  return lookupName(noopFuncs, n) || lookupName(mallocFuncs, n) ||
         lookupName(reallocFuncs, n) || lookupName(retArg0Funcs, n) ||
         lookupName(retArg2Funcs, n) || lookupName(memcpyFuncs, n) ||
         lookupName(convertFuncs, n);
}

void Andersen::addMemcpyConstraint(NodeIndex dst, NodeIndex src, std::optional<uint64_t> len) {
  unsigned idx = _memcpySites.size();
  _memcpySites.push_back({len, {}, {}});
  addDeferredCall(src, {DeferredCall::Memcpy, nullptr, idx, true});
  addDeferredCall(dst, {DeferredCall::Memcpy, nullptr, idx, false});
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
    NodeIndex objIndex = nodeFactory.createObjectNode(cs);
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
        addMemcpyConstraint(retIndex, oldIndex, std::nullopt);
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

      // arg idx -> formal arg; every following arg to the following param
      if (const std::optional<ArgRef> &d = (*p)[Role::DATA]) {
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

      if (const std::optional<ArgRef> &e = (*p)[Role::ENTRY]) {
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
