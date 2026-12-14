#pragma once

#include "llvm/IR/Instructions.h"
#include "llvm/ADT/DenseMap.h"
using namespace llvm;

typedef llvm::SmallVector<unsigned int, 4> FieldType;

struct NodeMapKey {
    const llvm::Value *v;
    FieldType path;

    bool operator==(const NodeMapKey &o) const {
        return v == o.v && path == o.path;
    }
};

namespace llvm {
    template <> struct DenseMapInfo<NodeMapKey> {
        static NodeMapKey getEmptyKey() {
            return NodeMapKey{ 
                DenseMapInfo<const llvm::Value*>::getEmptyKey(), 
                {} 
            };
        }

        static NodeMapKey getTombstoneKey() {
            return NodeMapKey {
                DenseMapInfo<const llvm::Value*>::getTombstoneKey(),
                {}
            };
        }

        static unsigned getHashValue(const NodeMapKey &k) {
            return hash_combine(k.v, hash_combine_range(k.path.begin(), k.path.end()));
        }

        static bool isEqual(const NodeMapKey &lhs, const NodeMapKey &rhs) {
            return lhs == rhs;
        }
    };
}

class NodeMap {
public:
    using NodeIndex = unsigned int;
    using NodeMapType = DenseMap<NodeMapKey, NodeIndex>;

    void insert(const llvm::Value *, FieldType = {}, NodeIndex = ~0u);
    NodeIndex get(const llvm::Value *, FieldType = {}) const;
    bool contains(const llvm::Value *, FieldType = {}) const;
    void erase(const llvm::Value *);

    const unsigned int size() const;
    NodeMapType::const_iterator begin() const;
    NodeMapType::const_iterator end() const;

private:
    static constexpr unsigned int InvalidIndex = ~0u;
    NodeMapKey hash(const llvm::Value*, FieldType) const;

    NodeMapType _map;
};
