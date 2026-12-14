#pragma once

#include "llvm/ADT/StringMap.h"
#include "llvm/IR/Function.h"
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

class OperationIndex {
public:
    OperationIndex(std::string);

    const Operation *lookup(const llvm::Function&) const;

private:
    llvm::StringMap<Operation> _operations;
};
