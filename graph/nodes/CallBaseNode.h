#pragma once

#include "graph/base/GraphInfo.h"
#include "graph/base/GraphNode.h"
#include "graph/nodes/FunctionNode.h"

#include <llvm/IR/Instructions.h>
#include <vector>

// TODO: function pointers and global aliases.
class CallBaseNode : public GraphNode {
public:
    CallBaseNode(const llvm::CallBase *inst, NodeManager *nodeMgr, std::vector<std::string_view> labels) :
        GraphNode(inst, nodeMgr, NodeType::CALL, "", labels) {

        // CallBase -> CALLS -> Function
        _function = &nodeMgr->getOrCreateNode<FunctionNode>(inst->getCalledFunction());
        addEdge(*_function, EdgeType::CALLS);

        // Arguments:
        _arguments.reserve(inst->arg_size());
        for (size_t i=0; i < inst->arg_size(); i++) {
            GraphNode &arg = nodeMgr->getOrCreateNode(*(inst->arg_begin() + i));
            _arguments.push_back(&arg);

            addEdge(arg, EdgeType::ARGUMENT);
            arg.addProperty(NodeProperty::ARGUMENT_IDX, std::to_string(i));
        }
    }

    virtual ~CallBaseNode() = default;

protected:
    const FunctionNode *_function = nullptr;
    std::vector<GraphNode*> _arguments;
};
