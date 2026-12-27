#pragma once

#include "graph/base/GraphInfo.h"
#include "graph/base/GraphNode.h"
#include "graph/base/LLVMUtility.h"
#include "graph/nodes/FunctionNode.h"
#include "graph/nodes/ParameterNode.h"
#include "llvm/IR/GlobalAlias.h"

#include <llvm/IR/Instructions.h>
#include <vector>

class CallBaseNode : public GraphNode {
public:
    static std::string getCallName(const llvm::CallBase *inst) {
        auto *f = llvm::dyn_cast<llvm::Function>(inst->getCalledOperand()->stripPointerCastsAndAliases());
        return f ? DisplayName::function(f->getName()) + "()" : "indirect call";
    }

    CallBaseNode(const llvm::CallBase *inst, NodeManager *nodeMgr, NodeType type, std::vector<std::string_view> labels) :
        GraphNode(inst, nodeMgr, type, getCallName(inst), labels) {

        const llvm::Value *calleeValue = inst->getCalledOperand()->stripPointerCastsAndAliases();
        const llvm::Function *callee = dyn_cast<llvm::Function>(calleeValue);

        // CallBase -> CALLS -> Function
        _calleeNode = &nodeMgr->getOrCreateNode(callee ? callee : calleeValue);
        addEdge(*_calleeNode, EdgeType::CALLS);

        // Arguments:
        _arguments.reserve(inst->arg_size());
        for (size_t i=0; i < inst->arg_size(); i++) {
            GraphNode &arg = nodeMgr->getOrCreateNode(*(inst->arg_begin() + i));
            _arguments.push_back(&arg);

            addEdge(arg, EdgeType::ARGUMENT, {{EdgeProperty::ARGUMENT_INDEX, std::to_string(i)}});
            arg.addProperty(NodeProperty::ARGUMENT_IDX, std::to_string(i));

            // Connection to parameter..if we can:
            if (callee && i < callee->arg_size()) {
                ParameterNode &parameter = nodeMgr->getOrCreateNode<ParameterNode>(callee->getArg(i));
                if (!arg.hasEdge(parameter, EdgeType::ARGUMENT_TO))
                    arg.addEdge(parameter, EdgeType::ARGUMENT_TO);
            }
        }
    }

    virtual ~CallBaseNode() = default;

    const GraphNode* getCalleeNode() const { return _calleeNode; }

protected:
    std::vector<GraphNode*> _arguments;

private:
    const GraphNode *_calleeNode = nullptr;
};
