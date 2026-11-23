#include "NodeManager.h"

#include "graph/base/GraphInfo.h"
#include "graph/nodes/AllocaNode.h"
#include "graph/nodes/AtomicCMPxCHGNode.h"
#include "graph/nodes/AtomicRMWNode.h"
#include "graph/nodes/BasicBlockNode.h"
#include "graph/nodes/BinaryOperatorNode.h"
#include "graph/nodes/BranchNode.h"
#include "graph/nodes/CallBrNode.h"
#include "graph/nodes/CallNode.h"
#include "graph/nodes/CastNode.h"
#include "graph/nodes/CompareNode.h"
#include "graph/nodes/ConstantIntNode.h"
#include "graph/nodes/ExtractValueNode.h"
#include "graph/nodes/GetElementPtrNode.h"
#include "graph/nodes/GlobalAliasNode.h"
#include "graph/nodes/GlobalVariableNode.h"
#include "graph/nodes/InsertValueNode.h"
#include "graph/nodes/InvokeNode.h"
#include "graph/nodes/LandingPadNode.h"
#include "graph/nodes/LoadNode.h"
#include "graph/nodes/MutexLockNode.h"
#include "graph/nodes/NullNode.h"
#include "graph/nodes/ParameterNode.h"
#include "graph/nodes/FunctionNode.h"
#include "graph/nodes/PhiNode.h"
#include "graph/nodes/ResumeNode.h"
#include "graph/nodes/ReturnNode.h"
#include "graph/nodes/SelectNode.h"
#include "graph/nodes/StoreNode.h"
#include "graph/nodes/FenceNode.h"
#include "graph/nodes/SwitchNode.h"
#include "graph/nodes/ThreadCreateNode.h"
#include "parsing/OperationParserPass.h"
// #include "parsing/PrimitiveParsingInfo.h"

#include "llvm/ADT/TypeSwitch.h"
#include "llvm/IR/Argument.h"
#include "llvm/IR/BasicBlock.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/GlobalVariable.h"
#include "llvm/IR/InstrTypes.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/Intrinsics.h"
#include "llvm/IR/IntrinsicInst.h"
#include "llvm/IR/Value.h"
#include "llvm/Support/Casting.h"

void NodeManager::registerNode(const llvm::Value *v, GraphNode *node) {
    _nodes.push_back(node);
    _value2NodeMap[v] = node;
}

GraphNode& NodeManager::getOrCreateNode(const llvm::Value *value) {
    if (_value2NodeMap.contains(value)) {
        GraphNode *node = _value2NodeMap[value];
        if (!alwaysCreateNodeType(node->getNodeType())) return *node;
    }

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
        .Case<llvm::Argument>([&](const llvm::Argument *v) {
            node = createNode<ParameterNode, llvm::Argument>(*v);
        })
        .Case<llvm::Function>([&](const llvm::Function *v) {
            node = createNode<FunctionNode, llvm::Function>(*v);
        })
        .Case<llvm::BasicBlock>([&](const llvm::BasicBlock *v) {
            node = createNode<BasicBlockNode, llvm::BasicBlock>(*v);
        })
        .Case<llvm::ConstantPointerNull>([&](const llvm::ConstantPointerNull *v) {
            node = createNode<NullNode, llvm::ConstantPointerNull>(*v);
        })
        .Case<llvm::GlobalAlias>([&](const llvm::GlobalAlias *v) {
            node = createNode<GlobalAliasNode, llvm::GlobalAlias>(*v);
        })
        .Case<llvm::GlobalVariable>([&](const llvm::GlobalVariable *v) {
            node = createNode<GlobalVariableNode, llvm::GlobalVariable>(*v);
        })
        .Case<llvm::UndefValue>([&](const llvm::UndefValue *v) {
            node = createNode<UndefNode, llvm::UndefValue>(*v);
        })
        // Constant Expressions are handled a bit differently:
        .Case<llvm::ConstantExpr>([&](const llvm::ConstantExpr *v) {
            // ..since it would be a pain to have to do some ConstantExpr node for all 6 types,
            // we treat the expr itself as if it was an instruction.
            node = handleInstruction(*v->getAsInstruction());
        })
        .Default([](const llvm::Value* v) {
            llvm::outs() << "Unhandled value type: " << *v << " (type= " << v->getValueID() << ")\n";
        });

    return node;
}

GraphNode* NodeManager::handleInstruction(const llvm::Instruction &instr) {
    // Intrinsics/ASM/Concurrency operations are called, so we handle as appropriate:
    if (instr.getOpcode() == llvm::Instruction::Call || instr.getOpcode() == llvm::Instruction::Invoke) {
        const llvm::CallBase *call = llvm::dyn_cast<llvm::CallBase>(&instr);

        // For now, we don't handle asm.
        if (call->isInlineAsm()) return nullptr;

        // TODO: sometime after llvm 17 this gets changed to use the new #dbg_declare records.
        if (call->getIntrinsicID() == llvm::Intrinsic::dbg_declare) {
            AllocaDbgDeclare::handleIntrinsic(llvm::dyn_cast<llvm::DbgDeclareInst>(&instr), this);
            return nullptr;
        }

        // Operation router:
        if (auto it = _instr2Op.find(&instr); it != _instr2Op.end()) {
            GraphNode *node = nullptr;
            switch (it->second.kind) {
                case THREAD_SPAWN: 
                    node = createNode<ThreadCreateNode, llvm::CallBase>(instr);
                    break;
            }
            node->handleOperation(it->second);
            return node;
        }
    }

    switch(instr.getOpcode()) {
        case llvm::Instruction::Alloca: { return createNode<AllocaNode, llvm::AllocaInst>(instr); }
        case llvm::Instruction::Store: { return createNode<StoreNode, llvm::StoreInst>(instr); }
        case llvm::Instruction::Load: { return createNode<LoadNode, llvm::LoadInst>(instr); }
        case llvm::Instruction::AtomicRMW: { return createNode<AtomicRMWNode, llvm::AtomicRMWInst>(instr); }
        case llvm::Instruction::AtomicCmpXchg: { return createNode<AtomicCMPxCHGNode, llvm::AtomicCmpXchgInst>(instr); }
        case llvm::Instruction::GetElementPtr: { return createNode<GetElementPtrNode, llvm::GetElementPtrInst>(instr); }
        case llvm::Instruction::Ret: { return createNode<ReturnNode, llvm::ReturnInst>(instr); }
        case llvm::Instruction::Fence: { return createNode<FenceNode, llvm::FenceInst>(instr); }
        case llvm::Instruction::Br: { return createNode<BranchNode, llvm::BranchInst>(instr); }
        case llvm::Instruction::Call: { return createNode<CallNode, llvm::CallInst>(instr); }
        case llvm::Instruction::Invoke: { return createNode<InvokeNode, llvm::InvokeInst>(instr); }
        case llvm::Instruction::PHI: { return createNode<PhiNode, llvm::PHINode>(instr); }
        case llvm::Instruction::Switch: { return createNode<SwitchNode, llvm::SwitchInst>(instr); }
        case llvm::Instruction::CallBr: { return createNode<CallBrNode, llvm::CallBrInst>(instr); }
        case llvm::Instruction::ExtractValue: { return createNode<ExtractValueNode, llvm::ExtractValueInst>(instr); }
        case llvm::Instruction::InsertValue: { return createNode<InsertValueNode, llvm::InsertValueInst>(instr); }
        case llvm::Instruction::Select: { return createNode<SelectNode, llvm::SelectInst>(instr); }
        case llvm::Instruction::LandingPad: { return createNode<LandingPadNode, llvm::LandingPadInst>(instr); }
        case llvm::Instruction::Resume: { return createNode<ResumeNode, llvm::ResumeInst>(instr); }

        // Cast Instructions
        case llvm::Instruction::Trunc:
        case llvm::Instruction::ZExt:
        case llvm::Instruction::SExt:
        case llvm::Instruction::FPToUI:
        case llvm::Instruction::FPToSI:
        case llvm::Instruction::UIToFP:
        case llvm::Instruction::SIToFP:
        case llvm::Instruction::FPTrunc:
        case llvm::Instruction::FPExt:
        case llvm::Instruction::PtrToInt:
        case llvm::Instruction::IntToPtr:
        case llvm::Instruction::BitCast:
        case llvm::Instruction::AddrSpaceCast: {
            return createNode<CastNode, llvm::CastInst>(instr);
        }

        // Comparison Instructions
        case llvm::Instruction::FCmp:
        case llvm::Instruction::ICmp: {
            return createNode<CompareNode, llvm::CmpInst>(instr);
        }

        // Binary Instructions:
        case llvm::Instruction::Shl:
        case llvm::Instruction::LShr:
        case llvm::Instruction::AShr:
        case llvm::Instruction::And:
        case llvm::Instruction::Or:
        case llvm::Instruction::Xor:
        case llvm::Instruction::Add:
        case llvm::Instruction::FAdd:
        case llvm::Instruction::Sub:
        case llvm::Instruction::FSub:
        case llvm::Instruction::Mul:
        case llvm::Instruction::FMul:
        case llvm::Instruction::UDiv:
        case llvm::Instruction::SDiv:
        case llvm::Instruction::FDiv:
        case llvm::Instruction::URem:
        case llvm::Instruction::SRem:
        case llvm::Instruction::FRem: {
            return createNode<BinaryOperatorNode, llvm::BinaryOperator>(instr);
        }

        case llvm::Instruction::Unreachable: { return nullptr; }

        default:
            llvm::outs() << "Unhandled instruction type: " << instr.getOpcodeName() << "\n";
            break;
    }
    return nullptr;
}
