#include "NodeManager.h"

#include "graph/nodes/AllocaNode.h"

void NodeManager::registerNode(const GraphNode *node) {
    _nodes.push_back(node);
}

GraphNode* NodeManager::getOrCreateNode(const llvm::Value *value) {
    if (_value2NodeMap.contains(value))
        return _value2NodeMap[value];

    return nullptr;
}

unsigned int NodeManager::getNextID() {
    return _idCounter++;
}

const std::vector<const GraphNode*>& NodeManager::getAllNodes() const {
    return _nodes;
}

GraphNode* NodeManager::handleInstruction(const llvm::Instruction &instr) {
    switch(instr.getOpcode()) {
        case llvm::Instruction::Alloca: {
            return createNode<AllocaNode, llvm::AllocaInst>(instr);
            break;
        }
        default:
            llvm::outs() << "Unhandled instruction type: " << instr.getOpcodeName() << "\n";
            break;
    }
    return nullptr;
}
