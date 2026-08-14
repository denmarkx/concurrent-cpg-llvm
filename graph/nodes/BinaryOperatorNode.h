#pragma once

#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>
#include <unordered_map>

static const std::unordered_map<unsigned int, std::string_view> BinaryOperationType = {
    {llvm::Instruction::Shl, "shl"},
    {llvm::Instruction::LShr, "lshr"},
    {llvm::Instruction::AShr, "ashr"},
    {llvm::Instruction::And, "and"},
    {llvm::Instruction::Or, "or"},
    {llvm::Instruction::Xor, "xor"},
    {llvm::Instruction::Add, "add"},
    {llvm::Instruction::FAdd, "fadd"},
    {llvm::Instruction::Sub, "sub"},
    {llvm::Instruction::FSub, "fsub"},
    {llvm::Instruction::Mul, "mul"},
    {llvm::Instruction::FMul, "fmul"},
    {llvm::Instruction::UDiv, "udiv"},
    {llvm::Instruction::SDiv, "sdiv"},
    {llvm::Instruction::FDiv, "fdiv"},
    {llvm::Instruction::URem, "urem"},
    {llvm::Instruction::SRem, "srem"},
    {llvm::Instruction::FRem, "frem"},
};

class BinaryOperatorNode : public GraphNode {
public:
    BinaryOperatorNode(const llvm::BinaryOperator *inst, NodeManager *nodeMgr): 
        GraphNode(inst, nodeMgr, NodeType::BINARY_OP, inst->getName().str(), {"BinaryOperator"}) {

        addProperty(NodeProperty::BIN_OPERATION, BinaryOperationType.at(inst->getOpcode()));

        addEdge(inst->getOperand(0), EdgeType::LHS);
        addEdge(inst->getOperand(1), EdgeType::RHS);
    }
};
