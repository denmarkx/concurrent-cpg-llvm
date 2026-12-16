#pragma once

#include "analysis/SyncModel.h"
#include "analysis/ThreadResolver.h"
#include "andersen/PointsToAnalysis.h"
#include "program/ProgramAnalysis.h"
#include "llvm/ADT/MapVector.h"
#include "llvm/ADT/SparseBitVector.h"
#include <cstdint>

struct Access {
    uint32_t instr;
    uint32_t size = 0;
    bool isWrite = false;
    bool atomic = false;
    llvm::SparseBitVector<> locations;
};

class Accesses {
public:
    void add(Access access, const PointsToAnalysis &pta);

    const llvm::MapVector<uint32_t, std::vector<uint32_t>> &getByObject() const;
    llvm::ArrayRef<Access> all() const;
    const Access &operator[](uint32_t k) const;

private:
    std::vector<Access> _accesses;
    llvm::MapVector<uint32_t, std::vector<uint32_t>> _byObject;
};

class Lockset {
public:
    Lockset(const ProgramAnalysis &P, const PointsToAnalysis &PTA, const ThreadResolver &TR,
        const std::vector<SyncEvent> &events);

    void run();

    const Accesses& getAccesses() const;

private:
    void buildAccesses();

private:
    const ProgramAnalysis &_p;
    const PointsToAnalysis &_pta;
    const ThreadResolver &_tr;
    const std::vector<SyncEvent> &_events;

    Accesses _acc;
};
