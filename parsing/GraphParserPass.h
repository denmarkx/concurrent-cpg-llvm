#pragma once

#include "graph/base/NodeManager.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/Instruction.h"

#include "llvm/Analysis/Passes.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/Value.h"
#include "llvm/Pass.h"

#include <type_traits>

class GraphParserPass : public llvm::ModulePass {
public:
    GraphParserPass() : llvm::ModulePass(ID) {}
    bool runOnModule(llvm::Module&) override;

public:
    static char ID;

private:
    const GraphNode* createInstructionNode(const llvm::Instruction&, NodeManager&);

    template <typename T, typename U>
    std::enable_if_t<std::is_base_of_v<GraphNode, T>, T*>
    const handleNode(const llvm::Instruction&, NodeManager&);
};
