#pragma once

#include "program/NamePattern.h"
#include "program/OperationKey.h"
#include "program/ProgramAnalysis.h"
#include "llvm/ADT/APInt.h"
#include "llvm/ADT/DenseMap.h"
#include "llvm/ADT/StringMap.h"
#include "llvm/IR/DataLayout.h"
#include "llvm/IR/Function.h"
#include "llvm/ADT/StringSwitch.h"
#include "llvm/IR/InstIterator.h"
#include "llvm/IR/InstrTypes.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/IntrinsicInst.h"
#include "llvm/Support/Regex.h"
#include <array>
#include <bitset>
#include <optional>
#include <string>
#include <filesystem>
#include <unordered_set>
#include <yaml-cpp/yaml.h>

enum class Event : uint8_t {
    NONE,
    THREAD_SPAWN,
    THREAD_JOIN,
    THREAD_EXIT,
    MUTEX_LOCK,
    MUTEX_UNLOCK,
    MUTEX_TRY_LOCK,
    COND_WAIT,
    COND_SIGNAL,
    RWLOCK_RDLOCK,
    RWLOCK_WRLOCK,
    SEM_INIT,
    SEM_WAIT,
    SEM_POST,
    BARRIER_INIT,
    BARRIER_WAIT,
    ONCE,
    CALLS,
    OPAQUE,
    COUNT,
};

enum class Role : uint8_t {
    HANDLE_OUT,
    HANDLE_IN,
    ENTRY,
    DATA,
    OBJECT,
    MUTEX,
    VALUE,
    RETVAL_OUT,
    COUNT,
};

enum ClosureRule : uint8_t {
    NONE,
    EXACT,
    CALL_OPERATOR
};

enum class ExceptionPolicy : uint8_t {
    NONE,
    TERMINATE,
    UNWIND,
};

enum class Language : uint8_t {
    UNKNOWN,
    C,
    CXX,
    RUST,
};

struct ArgRef {
    static constexpr uint8_t kRet = 0xff;
    static constexpr uint8_t kConst = 0xfe;

    uint8_t index;
    std::optional<uint32_t> deref;
    std::optional<int64_t> constant;
    bool closure = false;
    bool rest = false;
    bool invoke = false;
    uint8_t param = 0;
};

struct Operation {
    std::string symbol;
    Event event = Event::NONE;
    std::array<std::optional<ArgRef>, size_t(Role::COUNT)> roles;
    bool conditional = false;
    bool fromWrapper = false;
    bool nonZeroSuccess = false;
    bool recursive = false;
    std::string generic;

    const std::optional<ArgRef> &operator[](Role r) const {
        return roles[size_t(r)];
    }
};

struct Step {
    Event event;
    Role on;
};

typedef std::bitset<size_t(Role::COUNT)> RoleSet;

struct EventInfo {
    const char *name;
    RoleSet required;
    RoleSet optional;
};

struct Profile {
    Language lang = Language::UNKNOWN;
    ExceptionPolicy exceptions = ExceptionPolicy::UNWIND;
    ClosureRule closure = ClosureRule::NONE;
    std::vector<std::pair<std::string, std::string>> rewrites;
    std::vector<std::string> inlines;
    std::unordered_set<std::string> allocators;
    std::unordered_set<std::string> pure;
};

struct Match {
    const Operation *row = nullptr;
    std::string generic;
};

class OperationIndex {
public:
    OperationIndex(const std::string&);

    Match match(const llvm::Function&) const;
    const Operation *lookup(const llvm::Function&) const;

    const Profile *getProfile(Language l) const;
    ClosureRule getClosureRule(Language l) const;
    ExceptionPolicy getExceptionPolicy(const llvm::Function &f) const;
    Language getLanguage(const llvm::Function &f) const;

    void forget(const llvm::Function &f) const;

    bool isInlineHelper(const llvm::Function &f) const;
    bool isAllocator(const llvm::Function &f) const;
    bool isPure(const llvm::Function &f) const;
    bool promoteWrappers(const ProgramAnalysis &_p);

    const llvm::CallBase* findSinglePrimitive(const llvm::Function &f) const;
    const bool remapParameters(const llvm::CallBase &inner, ArgRef &r, bool &throughMemory);
    bool isOnlyForward(const llvm::Function &f, const llvm::CallBase &inner);

    Language getLanguageOfSymbol(const llvm::Function &f) const;
    const DemangledKey& getSymbolKey(const llvm::Function &f) const;
    std::string getSymbolKey(llvm::StringRef symbol) const;

    void addOperation(std::string symbol, Operation op);

private:
    void loadOperations(std::filesystem::path);
    Profile loadProfile(std::filesystem::path);

    void rewrite(std::string &name) const;
    std::optional<ArgRef> parseArg(const YAML::Node &v);
    Language getLanguageOfUnit(const llvm::Function &f) const;

    bool inSet(const NameSet &names, const llvm::Function &f) const;

private:
    inline std::optional<Role> role_from_str(llvm::StringRef str) {
        return llvm::StringSwitch<std::optional<Role>>(str)
            .Case("handle_out", Role::HANDLE_OUT)
            .Case("handle_in", Role::HANDLE_IN)
            .Case("entry", Role::ENTRY)
            .Case("data", Role::DATA)
            .Case("object", Role::OBJECT)
            .Case("mutex", Role::MUTEX)
            .Case("value", Role::VALUE)
            .Case("retval_out", Role::RETVAL_OUT)
            .Default(std::nullopt);
    }

    inline std::optional<Event> event_from_str(llvm::StringRef str) {
        return llvm::StringSwitch<std::optional<Event>>(str.lower())
            .Case("thread_spawn", Event::THREAD_SPAWN)
            .Case("thread_join", Event::THREAD_JOIN)
            .Case("thread_exit", Event::THREAD_EXIT)
            .Case("lock", Event::MUTEX_LOCK)
            .Case("unlock", Event::MUTEX_UNLOCK)
            .Case("try_lock", Event::MUTEX_TRY_LOCK)
            .Case("cond_wait", Event::COND_WAIT)
            .Case("cond_signal", Event::COND_SIGNAL)
            .Case("rd_lock", Event::RWLOCK_RDLOCK)
            .Case("wr_lock", Event::RWLOCK_WRLOCK)
            .Case("sem_init", Event::SEM_INIT)
            .Case("sem_wait", Event::SEM_WAIT)
            .Case("sem_post", Event::SEM_POST)
            .Case("barrier_init", Event::BARRIER_INIT)
            .Case("barrier_wait", Event::BARRIER_WAIT)
            .Case("once", Event::ONCE)
            .Case("calls", Event::CALLS)
            .Case("opaque", Event::OPAQUE)
            .Default(std::nullopt);
    }

private:
    llvm::StringMap<Operation> _operations;
    std::vector<Profile> _profiles;
    std::vector<std::pair<std::unique_ptr<llvm::Regex>, std::string>> _rewrites;
    std::vector<std::string> _inlines;
    std::vector<std::pair<NamePattern, Operation>> _patternRows;

    NameSet _allocators;
    NameSet _pures;

    mutable std::unordered_map<const llvm::Function*, DemangledKey> _keys;
    mutable llvm::DenseMap<const llvm::Function*, Language> _languages;
};

/*
 * Sort of another preliminary to wrappers, a function is a wrapper if forwarding is all it does.
*/
inline bool isOnlyForward(const llvm::Function &f, const llvm::CallBase &inner) {
    llvm::SmallPtrSet<const llvm::Value *, 16> operands;
    llvm::SmallVector<const llvm::Value *, 8> work(inner.arg_begin(), inner.arg_end());

    while (!work.empty()) {
        const llvm::Value *v = work.pop_back_val();

        if (!operands.insert(v).second)
            continue;
    
        if (auto *i = llvm::dyn_cast<llvm::Instruction>(v);
            i && (llvm::isa<llvm::GetElementPtrInst>(i) || llvm::isa<llvm::CastInst>(i) ||
                  llvm::isa<llvm::LoadInst>(i)))
            for (const llvm::Use &u : i->operands())
                work.push_back(u.get());
    }

    llvm::SmallPtrSet<const llvm::BasicBlock *, 8> unwind;
    for (const llvm::BasicBlock &b : f)
        if (b.isLandingPad())
            for (const llvm::BasicBlock *d : llvm::depth_first(&b))
                unwind.insert(d);

    for (const llvm::Instruction &i : llvm::instructions(f)) {
        if (&i == &inner || unwind.contains(i.getParent()) || operands.contains(&i))
            continue;

        if (i.isTerminator() || llvm::isa<llvm::DbgInfoIntrinsic>(i) || i.isLifetimeStartOrEnd())
            continue;

        if (auto *st = llvm::dyn_cast<llvm::StoreInst>(&i);
            st && llvm::isa<llvm::Argument>(st->getValueOperand()->stripPointerCasts()))
            continue;

        if (llvm::isa<llvm::GetElementPtrInst>(i) || llvm::isa<llvm::CastInst>(i))
            continue;
        return false;
    }
    return true;
}


inline bool promoteWrappers(OperationIndex &index, const ProgramAnalysis &_p) {
    bool changed = false;
    bool again = true;

    while(again) {
        again = false;

        for (const FunctionInfo &fi : _p.getFunctions()) {
            const llvm::Function &f = *fi.f;
            if (index.lookup(f))
                continue;
            
            const llvm::CallBase *inner = index.findSinglePrimitive(f);
            if (!inner)
                continue;

            Operation x = *index.lookup(*inner->getCalledFunction());

            // wrapper's own type args arent on the wrapped call's..
            if (!x.fromWrapper)
                x.generic = index.match(*inner->getCalledFunction()).generic;

            bool valid = true;
            bool throughMemory = false;

            for (std::optional<ArgRef> &r : x.roles) {
                if (r)
                    valid = valid && index.remapParameters(*inner, *r, throughMemory);
            }

            // so if an operand is found through a field that makes f a wrapper only if
            // forwarding is the only thing it actually does:
            valid = valid && (!throughMemory || isOnlyForward(f, *inner));

            if (!valid)
                continue;

            // Identify if the call's block post-doms the entry:
            x.conditional = x.conditional ||
                !_p.getPostDomTree(_p.getFuncId(&f)).dominates(inner->getParent(), &f.getEntryBlock());

            // Fairly confident that we can do this after everything..
            llvm::StringRef s = f.getName();
            s.consume_front("\1");
            x.symbol = s;
            x.fromWrapper = true;
            index.addOperation(x.symbol, x);

            again = true;
            changed = true;
        }
    }

    return changed;
}

inline Language getLanguageFromStr(std::string &str) {
    return llvm::StringSwitch<Language>(str)
        .Case("c", Language::C)
        .Case("cxx", Language::CXX)
        .Case("rust", Language::RUST)
        .Default(Language::UNKNOWN);
}

inline ClosureRule getClosureFromStr(std::string &str) {
    return llvm::StringSwitch<ClosureRule>(str)
        .Case("exact", ClosureRule::EXACT)
        .Case("call_operator", ClosureRule::CALL_OPERATOR)
        .Default(ClosureRule::NONE);
}

inline ExceptionPolicy getExceptionPolicyFromStr(std::string &str) {
    return llvm::StringSwitch<ExceptionPolicy>(str)
        .Case("unwind", ExceptionPolicy::UNWIND)
        .Case("terminate", ExceptionPolicy::TERMINATE)
        .Default(ExceptionPolicy::NONE);
}

inline int64_t getOffsetFrom(const llvm::DataLayout &layout, const llvm::Value *p, const llvm::Value *&base) {
    llvm::APInt offset(layout.getIndexTypeSizeInBits(p->getType()), 0);
    base = p->stripAndAccumulateConstantOffsets(layout, offset, true);
    return offset.getSExtValue();
}
