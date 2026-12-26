#include "GraphParserPass.h"

#include "llvm/ADT/DenseMap.h"
#include "llvm/IR/BasicBlock.h"
#include "llvm/IR/GlobalAlias.h"
#include "llvm/IR/GlobalVariable.h"
#include "llvm/IR/Instruction.h"
#include "llvm/IR/Intrinsics.h"
#include <utility>

#include "graph/base/GraphInfo.h"
#include "graph/nodes/BasicBlockNode.h"
#include "graph/nodes/FunctionNode.h"

bool GraphParserPass::runOnModule(llvm::Module &module) {
    if (_allGlobals) {
        for (const llvm::GlobalVariable &global : module.globals())
            _nodeMgr.getOrCreateNode(&global);

        for (const llvm::GlobalAlias &alias : module.aliases())
            _nodeMgr.getOrCreateNode(&alias);
    }

    llvm::DenseMap<const llvm::BasicBlock*, GraphNode*> firstOf;
    std::vector<std::pair<const llvm::Instruction*, GraphNode*>> terminators;

    // TODO: better handling of dbg

    for (const llvm::Function& function : module) {
        if (_keep && !_keep(function)) continue;

        FunctionNode &funcNode = _nodeMgr.getOrCreateNode<FunctionNode>(&function);
        
        for (const llvm::BasicBlock& block : function) {
            BasicBlockNode &blockNode = _nodeMgr.getOrCreateNode<BasicBlockNode>(&block);
            funcNode.insertBlock(&blockNode);
            blockNode.addEdge(funcNode, EdgeType::IN_FUNCTION);

            GraphNode *prev = nullptr;
            for (const llvm::Instruction& instruction : block) {
                GraphNode *node = &_nodeMgr.getOrCreateNode(&instruction);
                node->addEdge(blockNode, EdgeType::IN_BLOCK);
                node->addEdge(funcNode, EdgeType::IN_FUNCTION);

                blockNode.insertInstruction(node);

                // TODO:
                // cfg here perhaps
                if (prev) {
                    // todo
                } else {
                    firstOf[&block] = node;
                }
                prev = node;

                if (node->getNodeType() == NodeType::RETURN) {
                    funcNode.setReturn(dynamic_cast<ReturnNode*>(node));
                }

                if (node->isTerminator())
                    funcNode.insertTerminator(node);
            }
            if (prev)
                terminators.push_back({block.getTerminator(), prev});
        }

    }
    return false;
}

char GraphParserPass::ID = 0;
