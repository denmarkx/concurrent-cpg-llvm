#pragma once

#include "graph/base/GraphInfo.h"
#include "graph/base/GraphNode.h"
#include "graph/base/LLVMUtility.h"
#include "llvm/IR/Attributes.h"

#include <llvm/IR/Instructions.h>

class ParameterNode : public GraphNode {
public:
    ParameterNode(const llvm::Argument *v, NodeManager *nodeMgr): 
        GraphNode(v, nodeMgr, NodeType::PARAMETER, 
            v->hasName() ? v->getName().str() : "arg " + std::to_string(v->getArgNo()), {"Parameter"}) {

        addProperty(NodeProperty::TITLE, "parameter " + std::to_string(v->getArgNo()) + " of " +
            DisplayName::function(v->getParent()->getName()));

        addIfAttributeExists(v, NodeProperty::NON_NULL, llvm::Attribute::NonNull);
        addIfAttributeExists(v, NodeProperty::READ_ONLY, llvm::Attribute::ReadOnly);
        addIfAttributeExists(v, NodeProperty::WRITE_ONLY, llvm::Attribute::WriteOnly);
        addIfAttributeExists(v, NodeProperty::STRUCT_RET, llvm::Attribute::StructRet);

        addEdge(nodeMgr->getOrCreateNode(v->getParent()), EdgeType::PARAMETER_OF);
    }

    void setIndex(unsigned int index) {
        addProperty(NodeProperty::ARGUMENT_IDX, std::to_string(index));
    }

    void setArgument(const GraphNode *node) {
        _argument = node;
    }

private:
    void addIfAttributeExists(const llvm::Argument *v, NodeProperty property,
        llvm::Attribute::AttrKind kind) {
        
        if (v->hasAttribute(kind))
            addProperty(property, std::string_view("true"));
    }

private:
    const GraphNode *_argument = nullptr;
};
