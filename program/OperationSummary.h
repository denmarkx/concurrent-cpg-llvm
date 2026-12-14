#pragma once

#include "llvm/ADT/StringMap.h"
#include "llvm/IR/Function.h"
#include <optional>
#include <string>
#include <vector>

enum Event : uint8_t {
    NONE,
    THREAD_SPAWN,
};

struct Operation {
    std::string symbol;
    Event event = Event::NONE;
};

struct ArgRef {
    uint8_t index;
    std::optional<uint32_t> deref;
};

class OperationIndex {
public:
    OperationIndex(std::string);

    const Operation *lookup(const llvm::Function&) const;

private:
    llvm::StringMap<Operation> _operations;
};
