#pragma once

#include "llvm/ADT/DenseMap.h"
#include "llvm/ADT/StringMap.h"
#include "llvm/ADT/StringRef.h"
#include "llvm/IR/DataLayout.h"
#include "llvm/IR/DerivedTypes.h"
#include "llvm/IR/Metadata.h"
#include "llvm/IR/Type.h"
#include "llvm/IR/Value.h"
#include <array>
#include <optional>

struct HeapLayout {
    llvm::StructType *type = nullptr;
    const llvm::MDNode *tbaa = nullptr;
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
    std::optional<std::array<uint64_t, 3>> spanIn(const llvm::MDNode *n, uint64_t off) const;
    bool aggregateStartsWith(llvm::Type*, llvm::Type*);

private:
    const llvm::DataLayout &_dl;
    llvm::DenseMap<const llvm::Value*, std::optional<HeapLayout>> _cache;
};

inline const llvm::StringMap<uint64_t> &getScalarSizes() {
    static const llvm::StringMap<uint64_t> m = {
        {"omnipotent char", 1},
        {"_Bool", 1},
        {"bool", 1},
        {"char", 1},
        {"short", 2},
        {"int", 4},
        {"long", 8},
        {"long long", 16},
        {"__int128", 16},
        {"any pointer", 8},
        {"float", 4},
        {"double", 8},
        {"long double", 16},
        {"vtable pointer", 8},
    };
    return m;
}

inline llvm::StringRef nodeName(const llvm::MDNode *n) {
    if (!n || n->getNumOperands() == 0)
        return "";

    auto *mdStr = llvm::dyn_cast<llvm::MDString>(n->getOperand(0));
    return mdStr ? mdStr->getString() : "";
}

inline bool isScalar(const llvm::MDNode *n) {
    llvm::StringRef name = nodeName(n);
    return getScalarSizes().count(name) ||
        name.ends_with(" pointer") ||
        name.starts_with("p1 ") ||
        name.starts_with("p2 ") ||
        name.starts_with("p3 ");
}

inline uint64_t scalarSize(const llvm::MDNode *n) {
    llvm::StringRef name = nodeName(n);
    auto it = getScalarSizes().find(name);
    if (it != getScalarSizes().end())
        return it->second;

    if (name.ends_with(" pointer") || name.starts_with("p"))
        return 8;
    return 0;
}

inline bool isStructNode(const llvm::MDNode *n) {
    return n && n->getNumOperands() >= 3 &&
        (n->getNumOperands() % 2) == 1 &&
        !isScalar(n);
}
