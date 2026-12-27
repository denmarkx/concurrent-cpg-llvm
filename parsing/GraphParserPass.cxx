#include "GraphParserPass.h"

#include "llvm/ADT/DenseMap.h"
#include "llvm/Analysis/ValueTracking.h"
#include "llvm/IR/BasicBlock.h"
#include "llvm/IR/DebugInfoMetadata.h"
#include "llvm/IR/DebugProgramInstruction.h"
#include "llvm/IR/GlobalAlias.h"
#include "llvm/IR/GlobalVariable.h"
#include "llvm/IR/Instruction.h"
#include "llvm/IR/Intrinsics.h"
#include <utility>

#include "graph/base/GraphInfo.h"
#include "graph/nodes/AllocaNode.h"
#include "graph/nodes/BasicBlockNode.h"
#include "graph/nodes/FunctionNode.h"

namespace {
    void declare(NodeManager &nodeMgr, const llvm::Value *addr, const llvm::DILocalVariable *var) {
        if (const auto *alloca = llvm::dyn_cast_or_null<llvm::AllocaInst>(addr))
            if (var)
                nodeMgr.getOrCreateNode<AllocaNode>(alloca).setVariable(var);
    }

    CFGEdgeProperty getCFGType(const llvm::Instruction &t, unsigned int k) {
        if (const auto *br = llvm::dyn_cast<llvm::BranchInst>(&t))
            return br->isUnconditional() ? CFG_DEFAULT : k == 0 ? CFG_TRUE_PATH : CFG_FALSE_PATH;
        if (llvm::isa<llvm::SwitchInst>(t))
            return CFG_SWITCH;
        if (const auto *inv = llvm::dyn_cast<llvm::InvokeInst>(&t))
            return t.getSuccessor(k) == inv->getUnwindDest() ? CFG_UNWIND : CFG_DEFAULT;
        return CFG_TERMINATOR;
    }

    void addCFG(GraphNode &from, const GraphNode &to, CFGEdgeProperty type) {
        from.addEdge(to, EdgeType::CFG, {{EdgeProperty::CFG_TYPE, cfg_property_string(type)}});
    }
};

void GraphParserPass::finishNames(NodeManager &nodeMgr) {
    auto variable = [&](const llvm::Value *ptr) -> std::string {
        const llvm::Value *o = llvm::getUnderlyingObject(ptr, 8);
        const GraphNode *n = nodeMgr.find(o);
        auto *a = dynamic_cast<const AllocaNode *>(n);
        bool named = n && (llvm::isa<llvm::GlobalVariable>(o) || (a && a->hasVariable()));
        return named ? " " + n->getName() : "";
    };

    for (const GraphNode *c : nodeMgr.getAllNodes()) {
        GraphNode *n = const_cast<GraphNode *>(c);
        if (auto *i = llvm::dyn_cast_or_null<llvm::Instruction>(n->getValue())) {
            if (auto *s = llvm::dyn_cast<llvm::StoreInst>(i))
                n->setName("store" + variable(s->getPointerOperand()));
            else if (auto *l = llvm::dyn_cast<llvm::LoadInst>(i))
                n->setName("load" + variable(l->getPointerOperand()));
            else if (auto *r = llvm::dyn_cast<llvm::AtomicRMWInst>(i))
                n->setName("rmw" + variable(r->getPointerOperand()));
            else if (auto *x = llvm::dyn_cast<llvm::AtomicCmpXchgInst>(i))
                n->setName("cmpxchg" + variable(x->getPointerOperand()));
            else if (auto *a = dynamic_cast<AllocaNode *>(n); a ? !a->hasVariable() : !llvm::isa<llvm::CallBase>(i))
                n->setName(std::string(i->getOpcodeName()) + (i->hasName() ? " %" + i->getName().str() : ""));

            std::string loc = LLVMDebugUtil::location(i);
            n->addProperty(NodeProperty::TITLE, n->getName() + (loc.empty() ? "" : ", " + loc) + " in " +
                DisplayName::function(i->getFunction()->getName()));
        }
    }
}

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
                for (const llvm::DbgVariableRecord &rec : llvm::filterDbgVars(instruction.getDbgRecordRange())) {
                    if (rec.isDbgDeclare())
                        declare(_nodeMgr, rec.getVariableLocationOp(0), rec.getVariable());
                }

                GraphNode *node = &_nodeMgr.getOrCreateNode(&instruction);
                node->addEdge(blockNode, EdgeType::IN_BLOCK);
                node->addEdge(funcNode, EdgeType::IN_FUNCTION);

                blockNode.insertInstruction(node);

                if (prev) {
                    addCFG(*prev, *node, CFG_DEFAULT);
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

    for (auto [t, node] : terminators) {
        if (!t) continue;
        for (unsigned int k=0; k < t->getNumSuccessors(); k++) {
            if (GraphNode *to = firstOf.lookup(t->getSuccessor(k)))
                addCFG(*node, *to, getCFGType(*t, k));
        }
    }

    finishNames(_nodeMgr);
    return false;
}

char GraphParserPass::ID = 0;
