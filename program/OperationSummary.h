#pragma once

#include "llvm/ADT/StringMap.h"
#include "llvm/IR/Function.h"
#include <array>
#include <optional>
#include <string>

enum Event : uint8_t {
    NONE,
    THREAD_SPAWN,
};

enum Role : uint8_t {
    HANDLE_OUT,
    ENTRY,
    DATA,
    COUNT,
};

struct ArgRef {
    uint8_t index;
    std::optional<uint32_t> deref;
};

struct Operation {
    std::string symbol;
    Event event = Event::NONE;
    std::array<std::optional<ArgRef>, size_t(Role::COUNT)> roles;

    const std::optional<ArgRef> &operator[](Role r) const {
        return roles[size_t(r)];
    }
};

struct Step {
    Event event;
    Role on;
};

class OperationIndex {
public:
    OperationIndex(std::string);

    const Operation *lookup(const llvm::Function&) const;

private:
    llvm::StringMap<Operation> _operations;
};
