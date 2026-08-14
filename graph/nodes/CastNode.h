#pragma once

#include "graph/base/GraphInfo.h"
#include "graph/base/GraphNode.h"

#include <llvm/IR/Instructions.h>

// https://llvm.org/docs/LangRef.html#conversion-operations
// <result> = trunc <ty> <value> to <ty2>
// <result> = zext <ty> <value> to <ty2>
// <result> = sext <ty> <value> to <ty2>
// <result> = fptoui <ty> <value> to <ty2>
// <result> = fptosi <ty> <value> to <ty2>
// <result> = uitofp <ty> <value> to <ty2>
// <result> = sitofp <ty> <value> to <ty2>
// <result> = ptrtoint <ty> <value> to <ty2>
// <result> = ptrtoaddr <ty> <value> to <ty2>
// <result> = inttoptr <ty> <value> to <ty2>
// <result> = bitcast <ty> <value> to <ty2>
// <result> = fptrunc [fast-math flags]* <ty> <value> to <ty2>
// <result> = fpext [fast-math flags]* <ty> <value> to <ty2>
// <result> = addrspacecast <pty> <ptrval> to <pty2>
static std::unordered_map<uint8_t, std::string> CastLabelMap = {
    {llvm::Instruction::Trunc, "Trunc"},
    {llvm::Instruction::ZExt, "ZExt"},
    {llvm::Instruction::SExt, "SExt"},
    {llvm::Instruction::FPToSI, "FPToSI"},
    {llvm::Instruction::FPToUI, "FPToUI"},
    {llvm::Instruction::UIToFP, "UIToFP"},
    {llvm::Instruction::SIToFP, "SIToFP"},
    {llvm::Instruction::PtrToInt, "PtrToInt"},
    {llvm::Instruction::IntToPtr, "IntToPtr"},
    {llvm::Instruction::BitCast, "BitCast"},
    {llvm::Instruction::FPTrunc, "FPTrunc"},
    {llvm::Instruction::FPExt, "FPExt"},
    {llvm::Instruction::AddrSpaceCast, "AddrSpaceCast"},
};

class CastNode : public GraphNode {
public:
    CastNode(const llvm::CastInst *inst, NodeManager *nodeMgr) :
        GraphNode(inst, nodeMgr, NodeType::CAST, inst->getName().str(), {CastLabelMap[inst->getOpcode()]}) {

        addEdge(inst->getOperand(0), EdgeType::SOURCE);

        addProperty(NodeProperty::TYPE, getLLVMString(inst->getDestTy()));
        addProperty(NodeProperty::NEW_TYPE, getLLVMString(inst->getSrcTy()));
    }
};
