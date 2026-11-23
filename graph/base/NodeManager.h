#pragma once

struct GraphNode;

#include "parsing/OperationParserPass.h"
#include "parsing/GraphParserPass.h"
#include "graph/base/GraphInfo.h"

#include <llvm/ADT/DenseMap.h>
#include <llvm/IR/Value.h>
#include <vector>
#include <ranges>

class NodeManager {
public:
    GraphNode& getOrCreateNode(const llvm::Value *value);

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

    void registerOperation(const llvm::Instruction *instr, OperationKind opType) {
        _instr2Op.insert({instr, Operation(opType)});
    }

private:
    void registerNode(const llvm::Value*, GraphNode*);

private:
    friend GraphParserPass;

    GraphNode* handleInstruction(const llvm::Instruction&);
    GraphNode* handleValue(const llvm::Value&);

    template <typename T, typename U>
    std::enable_if_t<std::is_base_of_v<GraphNode, T>, T*>
    createNode(const llvm::Value &v) {
        const U *specInstr = llvm::dyn_cast<U>(&v);
        T *node = new T(specInstr, this);

        if (node->getName().empty())
            node->setNameAsDump();

        registerNode(&v, node);

        for (GraphNode *child : node->getChildren())
            registerNode(nullptr, child);

        node->postInit(specInstr);
        return node;
    }

private:
    llvm::DenseMap<const llvm::Instruction*, Operation> _instr2Op;
    llvm::DenseMap<const llvm::Value*, GraphNode*> _value2NodeMap;
    std::vector<const GraphNode*> _nodes;

    unsigned int _idCounter = 0;
};
