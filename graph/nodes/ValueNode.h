#include "graph/base/GraphInfo.h"
#include "graph/base/GraphNode.h"
#include "graph/base/NodeManager.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/GlobalIFunc.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/Metadata.h"

class ValueNode : public GraphNode {
public:
    ValueNode(const llvm::Value *v, NodeManager *nodeMgr) :
    GraphNode(v, nodeMgr, NodeType::UNKNOWN_NODE, v->getName().str(), {labelOf(v)}) {
        addProperty(NodeProperty::TYPE, getLLVMString(v->getType()));
    }

private: 
    static std::string_view labelOf(const llvm::Value *v) {
        if (llvm::isa<llvm::InlineAsm>(v)) return "InlineASM";
        if (llvm::isa<llvm::MetadataAsValue>(v)) return "Metadata";
        if (llvm::isa<llvm::ConstantFP>(v)) return "ConstantFP";
        if (llvm::isa<llvm::BlockAddress>(v)) return "BlockAddress";
        if (llvm::isa<llvm::GlobalIFunc>(v)) return "GlobalIFunc";
        return "Other";
    }
};

class InstructionNode : public GraphNode {
public:
    InstructionNode(const llvm::Instruction *inst, NodeManager *nodeMgr) :
    GraphNode(inst, nodeMgr, NodeType::UNKNOWN_NODE, inst->getName().str(), {"Instruction"}) {
        addProperty(NodeProperty::TYPE, getLLVMString(inst->getType()));
        for (const llvm::Use &op : inst->operands()) {
            if (!llvm::isa<llvm::BasicBlock>(op.get()))
                addEdge(op.get(), EdgeType::SOURCE);
        }
    }

    bool isTerminator() const override {
        return llvm::isa_and_nonnull<llvm::UnreachableInst>(getValue());
    }

};
