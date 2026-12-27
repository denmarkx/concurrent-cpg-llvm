#pragma once

struct GraphNode;

#include "parsing/GraphParserPass.h"

#include <llvm/ADT/DenseMap.h>
#include <llvm/IR/Value.h>
#include <vector>
#include <ranges>

class NodeManager {
public:
    ~NodeManager();

    GraphNode& getOrCreateNode(const llvm::Value *value);
    GraphNode* find(const llvm::Value *value) const { return _value2NodeMap.lookup(value); }

    const std::vector<const GraphNode*>& getAllNodes() const;
    unsigned int getNextID();

public:
    template <typename T>
    T& getOrCreateNode(const llvm::Value *value) {
        GraphNode &nodeRef = getOrCreateNode(value);

        T* node = dynamic_cast<T*>(&nodeRef);
        assert(node != nullptr && "getOrCreateNode<T>: Failed to cast node to T.");
        return *node;
    }

    // TODO: it would probably be better to make nodeType static per class
    // because then i can do soemthing like return n->nodeTy == T::nodeType and filter to return T.
    template <typename T>
    auto getAllNodesOfType() {
        return _nodes
            | std::views::filter([](const GraphNode *n) {
                return dynamic_cast<const T*>(n) != nullptr;
            })
            | std::views::transform([](const GraphNode *n) {
                return dynamic_cast<const T*>(n);
            });
    }

private:
    void registerNode(const llvm::Value*, GraphNode*);
    void registerChild(GraphNode*);

private:
    friend GraphParserPass;

    GraphNode* handleInstruction(const llvm::Instruction&);
    GraphNode* handleValue(const llvm::Value&);

    template <typename T, typename U>
    std::enable_if_t<std::is_base_of_v<GraphNode, T>, T*>
    createNode(const llvm::Value &v) {
        const U *specInstr = llvm::dyn_cast<U>(&v);
        _constructing.insert(&v);

        T *node = new T(specInstr, this);
        _constructing.erase(&v);

        if (node->getName().empty())
            node->setNameAsDump();

        registerNode(&v, node);

        for (GraphNode *child : node->getChildren())
            registerChild(child);

        _pending.push_back([node, specInstr] { node->postInit(specInstr); });
        return node;
    }

    void runPending();

private:
    llvm::DenseMap<const llvm::Value*, GraphNode*> _value2NodeMap;
    llvm::DenseSet<const llvm::Value*> _constructing;

    std::vector<const GraphNode*> _nodes;
    std::vector<std::function<void()>> _pending;

    unsigned int _idCounter = 0;
    unsigned int _depth = 0;
    bool _flushing = false;
};
