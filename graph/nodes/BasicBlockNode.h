#pragma once

#include "graph/base/GraphInfo.h"
#include "graph/base/GraphNode.h"
#include "graph/base/LLVMUtility.h"

#include <llvm/IR/Instructions.h>

class BasicBlockNode : public GraphNode {
public:
    BasicBlockNode(const llvm::BasicBlock *bb, NodeManager *nodeMgr) :
        GraphNode(bb, nodeMgr, NodeType::BASIC_BLOCK,
            bb->getName().empty() ? "entry" : bb->getName().str(), {"BasicBlock"}) {

            std::string fn = DisplayName::function(bb->getParent()->getName());
            std::string loc = "";

            for (const llvm::Instruction &i : *bb)
                if (!(loc = LLVMDebugUtil::location(&i)).empty())
                    break;
            setName(fn + (loc.empty() ? "" : loc.substr(loc.rfind(':'))));
            addProperty(NodeProperty::TITLE, "block " + (
                bb->hasName() ? bb->getName().str() + " " : "") + "of " + fn +
                (loc.empty() ? "" : ", from " + loc)
            );

            if (!loc.empty())
                addProperty(NodeProperty::LOC, loc);
        }

    /*
     * Returns vector of all instructions in this block in the order they were evaluated.
    */
    const std::vector<const GraphNode*>& getInstructions() const {
        return _instructions;
    }

    void insertInstruction(const GraphNode* node) {
        _instructions.push_back(node);
    }

private:
    std::vector<const GraphNode*> _instructions;
};
