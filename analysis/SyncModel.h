#pragma once

#include "andersen/PointsToAnalysis.h"
#include "program/OperationSummary.h"
#include "program/ProgramAnalysis.h"
#include "llvm/ADT/ArrayRef.h"
#include "llvm/ADT/SparseBitVector.h"
#include <array>
#include <vector>

struct Thread;

enum class SyncKind {
    NO_SYNC,
    SPAWN,
    ATOMIC,
    JOIN,
    LOCK,
    UNLOCK,
    TRYLOCK,
    RDLOCK,
    COND_WAIT,
    COND_SIGNAL,
    SEM_INIT,
    SEM_WAIT,
    SEM_POST,
    BARRIER_INIT,
    BARRIER_WAIT,
    ONCE,
};

struct SyncEvent {
    uint32_t instr;
    SyncKind kind;
    const Operation *op;
    llvm::SparseBitVector<> locations;
    uint32_t lockLocation = ~0u;
    bool strong = false;
    bool hasSingleCallee = false;
    uint8_t step = 0;
};

std::vector<SyncEvent> buildSyncEvents(const ProgramAnalysis &p, const PointsToAnalysis &pta, const OperationIndex &s);
llvm::ArrayRef<SyncEvent> getEventsAt(llvm::ArrayRef<SyncEvent> events, uint32_t i);
bool mayJoin(const SyncEvent &join, const Thread &t);

template <typename E>
constexpr auto to_idx(E e) {
    return static_cast<std::underlying_type_t<E>>(e);
}

constexpr auto PrimitiveToSyncKind = []() {
    std::array<SyncKind, to_idx(Event::COUNT)> map{};
    map[to_idx(Event::THREAD_SPAWN)] = SyncKind::SPAWN;
    map[to_idx(Event::THREAD_JOIN)] = SyncKind::JOIN;
    map[to_idx(Event::MUTEX_LOCK)] = SyncKind::LOCK;
    map[to_idx(Event::MUTEX_UNLOCK)] = SyncKind::UNLOCK;
    map[to_idx(Event::MUTEX_TRY_LOCK)] = SyncKind::TRYLOCK;
    map[to_idx(Event::RWLOCK_RDLOCK)] = SyncKind::RDLOCK;
    map[to_idx(Event::RWLOCK_WRLOCK)] = SyncKind::LOCK;
    map[to_idx(Event::COND_WAIT)] = SyncKind::COND_WAIT;
    map[to_idx(Event::COND_SIGNAL)] = SyncKind::COND_SIGNAL;
    map[to_idx(Event::SEM_INIT)] = SyncKind::SEM_INIT;
    map[to_idx(Event::SEM_WAIT)] = SyncKind::SEM_WAIT;
    map[to_idx(Event::SEM_POST)] = SyncKind::SEM_POST;
    map[to_idx(Event::BARRIER_INIT)] = SyncKind::BARRIER_INIT;
    map[to_idx(Event::BARRIER_WAIT)] = SyncKind::BARRIER_WAIT;
    map[to_idx(Event::ONCE)] = SyncKind::ONCE;
    return map;
}();

constexpr SyncKind getSyncKind(Event e) {
    const auto idx = to_idx(e);
    if (idx < 0 || idx >= PrimitiveToSyncKind.size())
        return SyncKind::NO_SYNC;
    return PrimitiveToSyncKind[idx];
}
