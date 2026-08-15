#pragma once

#include "graph/base/GraphNode.h"
#include "graph/base/LLVMUtility.h"
#include "graph/base/NodeManager.h"
#include "llvm/IR/Argument.h"
#include "llvm/IR/DebugInfoMetadata.h"
#include "llvm/IR/IntrinsicInst.h"
#include "llvm/IR/Metadata.h"

#include <llvm/IR/Instructions.h>

class AllocaNode;
namespace AllocaDbgDeclare {
    void setIntrinsicInfo(AllocaNode &, llvm::DILocalVariable*);
};

class AllocaNode : public GraphNode {
public:
    AllocaNode(const llvm::AllocaInst *inst, NodeManager *nodeMgr): 
        GraphNode(inst, nodeMgr, NodeType::ALLOCA, inst->getName().str(), {"Alloca"}) {

        addProperty(NodeProperty::ALLOCATED_TYPE, getLLVMString(inst->getAllocatedType()));
        addProperty(NodeProperty::TYPE, getLLVMString(inst->getType()));
    }

private:
    friend void AllocaDbgDeclare::setIntrinsicInfo(AllocaNode&, llvm::DILocalVariable*);
};

namespace AllocaDbgDeclare {
    // @llvm.dbg.declare(metadata ptr, <DILocalVariable>, metadata)
    //  where metadata ptr corresponds to an alloca instruction.
    inline void handleIntrinsic(const llvm::DbgDeclareInst *call, NodeManager *nodeMgr) {
        AllocaNode &node = nodeMgr->getOrCreateNode<AllocaNode>(call->getVariableLocationOp(0));
        llvm::DILocalVariable *dbgVariable = call->getVariable();
        setIntrinsicInfo(node, dbgVariable);
    }

    inline void setIntrinsicInfo(AllocaNode &obj, llvm::DILocalVariable *dbgVariable) {
        obj.setName(dbgVariable->getName().str());
        obj.addProperty(NodeProperty::ALLOCATED_TYPE, 
            LLVMDebugUtil::getTypeStr(dbgVariable->getRawType()));
        obj.addProperties({
            {NodeProperty::DBG_FILE, dbgVariable->getFile()->getFilename().str()},
            {NodeProperty::DBG_LINE, std::to_string(dbgVariable->getLine())},
        });
    }

};
