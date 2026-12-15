#pragma once

#include "andersen/PointsToAnalysis.h"
#include "program/OperationSummary.h"
#include "program/ProgramAnalysis.h"
#include "llvm/ADT/ArrayRef.h"
#include "llvm/ADT/SparseBitVector.h"
#include <array>
#include <vector>

enum class SyncKind {
    NO_SYNC,
    SPAWN,
    ATOMIC,
};

struct SyncEvent {
    uint32_t instr;
    SyncKind kind;
    const Operation *op;
    llvm::SparseBitVector<> locations;
};

std::vector<SyncEvent> buildSyncEvents(const ProgramAnalysis &p, const PointsToAnalysis &pta, const OperationIndex &s);
llvm::ArrayRef<SyncEvent> getEventsAt(llvm::ArrayRef<SyncEvent> events, uint32_t i);

template <typename E>
constexpr auto to_idx(E e) {
    return static_cast<std::underlying_type_t<E>>(e);
}

constexpr auto PrimitiveToSyncKind = []() {
    std::array<SyncKind, to_idx(Event::COUNT)> map{};
    map[to_idx(Event::THREAD_SPAWN)] = SyncKind::SPAWN;
    return map;
}();

constexpr SyncKind getSyncKind(Event e) {
    const auto idx = to_idx(e);
    if (idx < 0 || idx >= PrimitiveToSyncKind.size())
        return SyncKind::NO_SYNC;
    return PrimitiveToSyncKind[idx];
}
