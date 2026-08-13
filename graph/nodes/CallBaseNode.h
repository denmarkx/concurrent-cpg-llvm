#pragma once

#include "graph/base/GraphInfo.h"
#include "graph/base/GraphNode.h"
#include "graph/nodes/FunctionNode.h"
#include "graph/nodes/ParameterNode.h"

#include <llvm/IR/Instructions.h>
#include <vector>

// TODO: function pointers and global aliases.
class CallBaseNode : public GraphNode {
public:
    CallBaseNode(const llvm::CallBase *inst, NodeManager *nodeMgr, std::vector<std::string_view> labels) :
        GraphNode(inst, nodeMgr, NodeType::CALL, "", labels) {

        const llvm::Function *callee = inst->getCalledFunction();
        if (!callee) return;

        // CallBase -> CALLS -> Function
        _function = &nodeMgr->getOrCreateNode<FunctionNode>(callee);
        addEdge(*_function, EdgeType::CALLS);

        // Arguments:
        _arguments.reserve(inst->arg_size());
        for (size_t i=0; i < inst->arg_size(); i++) {
            GraphNode &arg = nodeMgr->getOrCreateNode(*(inst->arg_begin() + i));
            _arguments.push_back(&arg);

            addEdge(arg, EdgeType::ARGUMENT);
            arg.addProperty(NodeProperty::ARGUMENT_IDX, std::to_string(i));

            // Connection to parameter:
            ParameterNode &parameter = nodeMgr->getOrCreateNode<ParameterNode>(callee->getArg(i));
            parameter.setArgument(&arg);
        }
    }

    virtual ~CallBaseNode() = default;

protected:
    const FunctionNode *_function = nullptr;
    std::vector<GraphNode*> _arguments;
};
