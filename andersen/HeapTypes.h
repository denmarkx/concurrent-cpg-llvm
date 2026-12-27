#pragma once

#include "llvm/ADT/DenseMap.h"
#include "llvm/IR/DataLayout.h"
#include "llvm/IR/DerivedTypes.h"
#include "llvm/IR/Type.h"
#include "llvm/IR/Value.h"
#include <array>
#include <optional>

struct HeapLayout {
    llvm::StructType *type = nullptr;
};

/*
 * Attempts to determine the datatype of memory from malloc by 
 * sniffing through what actually uses the stack slot.
 *
 * EX: GEP usually includes a datatype for trivial operations, so
 * that would help figure out the type of what we malloc'd.
 * more often than not, especially in Rust IRs, the gep operation 
 * is translated into bytes..so in cases like that we seek to look at
 * casts, loads, store into global, etc.
 *
 * If it's determined that there are two+ possible types, we assume no type.
*/
class HeapTypes {
public:
    explicit HeapTypes(const llvm::DataLayout &layout) : _dl(layout) {}
    const HeapLayout *layoutOf(const llvm::Value *site);
    std::optional<std::array<uint64_t, 3>> memberAt(const HeapLayout &l, uint64_t at) const;

private:
    std::optional<std::array<uint64_t, 3>> arrayIn(llvm::Type *t, uint64_t off, const llvm::DataLayout &dl) const;
    bool aggregateStartsWith(llvm::Type*, llvm::Type*);

private:
    const llvm::DataLayout &_dl;
    llvm::DenseMap<const llvm::Value*, std::optional<HeapLayout>> _cache;
};