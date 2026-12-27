#pragma once

#include "graph/base/GraphInfo.h"
#include "graph/base/GraphNode.h"
#include "graph/base/LLVMUtility.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/IR/DebugInfoMetadata.h"
#include "llvm/IR/GlobalVariable.h"

class GlobalVariableNode : public GraphNode {
public:
    GlobalVariableNode(const llvm::GlobalVariable *inst, NodeManager *nodeMgr) :
        GraphNode(inst, nodeMgr, NodeType::GLOBAL_VARIABLE,
            DisplayName::function(inst->getName().ltrim('.')), {"GlobalVariable"}) {

        llvm::SmallVector<llvm::DIGlobalVariableExpression*, 1> gves;
        inst->getDebugInfo(gves);

        if (gves.empty() || !gves[0]->getVariable())
            return;

        const llvm::DIGlobalVariable *v = gves[0]->getVariable();
        setName(v->getName().str());

        addProperties({
            {NodeProperty::TITLE, "global " + v->getName().str()},
            {NodeProperty::DBG_FILE, v->getFilename().str()},
            {NodeProperty::DBG_LINE, std::to_string(v->getLine())},
            {NodeProperty::LOC, LLVMDebugUtil::location(v->getFilename(), v->getLine())},
        });
    }
};
