#pragma once

#include "program/Profile.h"
#include "program/ProgramAnalysis.h"
#include "llvm/ADT/StringMap.h"
#include "llvm/IR/Function.h"
#include "llvm/ADT/StringSwitch.h"
#include "llvm/IR/InstrTypes.h"
#include <array>
#include <bitset>
#include <optional>
#include <string>
#include <filesystem>

// TODO: i think its a bit misleading to call this an event here
// even though it technically (will be) one..at this point is just a primitive type.
enum class Event : uint8_t {
    NONE,
    THREAD_SPAWN,
    THREAD_JOIN,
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
    COUNT,
};

struct ArgRef {
    uint8_t index;
    std::optional<uint32_t> deref;
    std::optional<int64_t> constant;
};

struct Operation {
    std::string symbol;
    Event event = Event::NONE;
    std::array<std::optional<ArgRef>, size_t(Role::COUNT)> roles;
    bool conditional = false;
    bool fromWrapper = false;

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

class OperationIndex {
public:
    OperationIndex(const std::string&, const ProgramAnalysis &P);

    const Operation *lookup(const llvm::Function&) const;

private:
    void loadOperations(std::filesystem::path);
    void loadProfile(std::filesystem::path);

    bool promoteWrappers();
    const llvm::CallBase* findSinglePrimitive(const llvm::Function &f) const;
    const bool remapParameters(const llvm::CallBase &inner, ArgRef &r);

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
            .Default(std::nullopt);
    }

private:
    llvm::StringMap<Operation> _operations;
    std::optional<Profile> _profile;
    const ProgramAnalysis& _p;
};
