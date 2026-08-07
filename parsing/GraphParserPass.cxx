#include "GraphParserPass.h"

#include "llvm/IR/BasicBlock.h"

#include "graph/base/NodeManager.h"
#include "graph/nodes/AllocaNode.h"
#include "graph/nodes/BasicBlockNode.h"
#include "graph/nodes/FunctionNode.h"

bool GraphParserPass::runOnModule(llvm::Module &module) {
    NodeManager *nodeMgr = new NodeManager();

    for (const llvm::Function& function : module) {
        FunctionNode *funcNode = new FunctionNode(&function, nodeMgr);
        nodeMgr->registerNode(funcNode);
        
        for (const llvm::BasicBlock& block : function) {
            BasicBlockNode *blockNode = new BasicBlockNode(&block, nodeMgr);
            nodeMgr->registerNode(blockNode);

            for (const llvm::Instruction& instruction : block) {
                const GraphNode *node = createInstructionNode(instruction, *nodeMgr);
                nodeMgr->registerNode(node);
            }
        }

    }
    return false;
}

const GraphNode* GraphParserPass::createInstructionNode(const llvm::Instruction &instr, NodeManager &nodeMgr) {
    switch(instr.getOpcode()) {
        case llvm::Instruction::Alloca: {
            return handleNode<AllocaNode, llvm::AllocaInst>(instr, nodeMgr);
            break;
        }
        default:
            llvm::outs() << "Unhandled instruction type: " << instr.getOpcodeName() << "\n";
            break;
    }
    return nullptr;
}

template <typename T, typename U>
std::enable_if_t<std::is_base_of_v<GraphNode, T>, T*>
const GraphParserPass::handleNode(const llvm::Instruction &instr, NodeManager &nodeMgr) {
    const U *specInstr = llvm::dyn_cast<U>(&instr);
    return new T(specInstr, &nodeMgr);
}

char GraphParserPass::ID = 0;
static llvm::RegisterPass<GraphParserPass> X("parse", "GraphParserPass", true, true);
