#include "Andersen.h"
#include "Constraint.h"
#include "NodeFactory.h"
#include "NodeMapUtil.h"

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

  // handle allockind("alloc") annotations or realloc.
  AllocFnKind kind = f->getAttributes().getAllocKind();
  bool isReallocLike = lookupName(reallocFuncs, n) ||
                       (kind & AllocFnKind::Realloc) != AllocFnKind::Unknown;
  if (lookupName(mallocFuncs, n) || isReallocLike ||
      (kind & AllocFnKind::Alloc) != AllocFnKind::Unknown) {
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
    llvm::errs() << "!_prims\n";
    return false;
  }

  const Operation *p = _primitives->lookup(*f);
  if (!p) {
    llvm::errs() << "!p\n";
    return false;
  }

  // TODO: wrapper promo
  // const Operation *v = _primitives->lookup(*cs->getFunction());
  // if (v) return true;

  switch(p->event) {
    case Event::THREAD_SPAWN: {
      llvm::errs() << "ts\n";
      unsigned int idx = spawnSites.size();
      NodeIndex data = (*p)[Role::DATA] ? argumentNode(cs, *(*p)[Role::DATA]) : AndersNodeFactory::InvalidIndex;
      llvm::errs() << "data = " << data << "\n";
      spawnSites.push_back({cs, p, data, {}});

      if ((*p)[Role::ENTRY]) {
        llvm::errs() << "role = entry\n";
        NodeIndex entry = argumentNode(cs, *(*p)[Role::ENTRY]);
        llvm::errs() << "entry = " << entry << "\n";
        if (entry != AndersNodeFactory::InvalidIndex) {
          llvm::errs() << "deferred routine pb to solver\n";
          llvm::errs() << "   cs = " << *cs << "\n";
          llvm::errs() << "   idx = " << idx << "\n";
          addDeferredCall(entry, {DeferredCall::Spawn, cs, idx});
        }
      }
      return true;
      break;
    }
    default:
      return true;
  }
}

void Andersen::bindSpawnRoutine(unsigned idx, const Function *routine) {
  llvm::errs() << "bindSpawnRoutine\n";
  if (llvm::is_contained(spawnSites[idx].routines, routine))
    return;

  llvm::errs() << "aft is cont\n";

  spawnSites[idx].routines.push_back(routine);
  NodeIndex data = spawnSites[idx].data;

  if (routine->isDeclaration())
    return;

  if (data != AndersNodeFactory::InvalidIndex && routine->arg_size() > 0
    && typeContainsPointer(routine->getArg(0)->getType())) {
    addConstraint(AndersConstraint::COPY, nodeFactory.getValueNodeFor(routine->getArg(0)), data);
  }

  NodeIndex retIdx = nodeFactory.getReturnNodeFor(routine);
  if (retIdx != AndersNodeFactory::InvalidIndex) {
    _routineRets.push_back(retIdx);
    // TODO: join idx in join retvals should have a copy constraint to retidx.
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
