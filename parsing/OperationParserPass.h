#pragma once

#include "llvm/IR/Instruction.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/Value.h"
#include "llvm/Pass.h"
#include <unordered_map>

class NodeManager;

enum OperationKind : uint8_t {
    THREAD_SPAWN,
};

struct Operation {
    OperationKind kind;
};

struct ThreadOperation {

};

class OperationParserPass : public llvm::ModulePass {
public:
    explicit OperationParserPass(NodeManager &nodeMgr) : llvm::ModulePass(ID), _nodeMgr(nodeMgr) {}
    bool runOnModule(llvm::Module&) override;

public:
    static char ID;

private:
    NodeManager &_nodeMgr;

    const std::unordered_map<std::string_view, OperationKind> OperationOracle = {
        {"std::thread::functions::spawn", OperationKind::THREAD_SPAWN}
    };
};
