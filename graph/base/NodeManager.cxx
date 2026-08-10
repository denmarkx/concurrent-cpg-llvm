#include "NodeManager.h"

#include "graph/nodes/AllocaNode.h"
#include "graph/nodes/ConstantIntNode.h"
#include "graph/nodes/LoadNode.h"
#include "graph/nodes/StoreNode.h"

#include "llvm/ADT/TypeSwitch.h"

void NodeManager::registerNode(const llvm::Value *v, GraphNode *node) {
    _nodes.push_back(node);
    _value2NodeMap[v] = node;
}

GraphNode& NodeManager::getOrCreateNode(const llvm::Value *value) {
    if (_value2NodeMap.contains(value))
        return *_value2NodeMap[value];

    if (const auto *instr = llvm::dyn_cast<llvm::Instruction>(value)) {
        auto node = handleInstruction(*instr);
        assert(node != nullptr);
        return *node;
    }

    auto node = handleValue(*value);
    assert(node != nullptr);
    return *node;
}

unsigned int NodeManager::getNextID() {
    return _idCounter++;
}

const std::vector<const GraphNode*>& NodeManager::getAllNodes() const {
    return _nodes;
}

GraphNode* NodeManager::handleValue(const llvm::Value &value) {
    GraphNode *node = nullptr;

    llvm::TypeSwitch<const llvm::Value *>(&value)
        .Case<llvm::ConstantInt>([&](const llvm::ConstantInt *v) {
            node = createNode<ConstantIntNode, llvm::ConstantInt>(*v);
        })
        .Default([](const llvm::Value* v) { 
            llvm::outs() << "Unhandled value type: " << *v << "\n";
        });

    return node;
}

GraphNode* NodeManager::handleInstruction(const llvm::Instruction &instr) {
    switch(instr.getOpcode()) {
        case llvm::Instruction::Alloca: { return createNode<AllocaNode, llvm::AllocaInst>(instr); }
        case llvm::Instruction::Store: { return createNode<StoreNode, llvm::StoreInst>(instr); }
        case llvm::Instruction::Load: { return createNode<LoadNode, llvm::LoadInst>(instr); }

        default:
            llvm::outs() << "Unhandled instruction type: " << instr.getOpcodeName() << "\n";
            break;
    }
    return nullptr;
}
