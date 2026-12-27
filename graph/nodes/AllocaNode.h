#pragma once

#include "graph/base/GraphInfo.h"
#include "graph/base/GraphNode.h"
#include "graph/base/LLVMUtility.h"
#include "graph/base/NodeManager.h"
#include "llvm/IR/Argument.h"
#include "llvm/IR/DebugInfoMetadata.h"
#include "llvm/IR/IntrinsicInst.h"
#include "llvm/IR/Metadata.h"

#include <llvm/IR/Instructions.h>

class AllocaNode : public GraphNode {
public:
    AllocaNode(const llvm::AllocaInst *inst, NodeManager *nodeMgr): 
        GraphNode(inst, nodeMgr, NodeType::ALLOCA, inst->getName().str(), {"Alloca"}) {

        addProperty(NodeProperty::ALLOCATED_TYPE, getLLVMString(inst->getAllocatedType()));
        addProperty(NodeProperty::TYPE, getLLVMString(inst->getType()));
    }

    void setVariable(const llvm::DILocalVariable *dbgVar) {
        _hasVariable = true;
        setName(dbgVar->getName().str());
        addProperty(NodeProperty::ALLOCATED_TYPE, LLVMDebugUtil::getTypeStr(dbgVar->getRawType()));
        addProperties({
            {NodeProperty::DBG_FILE, dbgVar->getFile() ? dbgVar->getFile()->getFilename().str() : ""},
            {NodeProperty::DBG_LINE, std::to_string(dbgVar->getLine())},
        });
    }

    bool hasVariable() const {
        return _hasVariable;
    }

private:
    bool _hasVariable =false;
};
