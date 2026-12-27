#pragma once

#include "graph/base/GraphInfo.h"
#include "graph/base/GraphNode.h"
#include "graph/base/LLVMUtility.h"
#include "graph/nodes/BasicBlockNode.h"
#include "graph/nodes/ParameterNode.h"
#include "graph/nodes/ReturnNode.h"
#include "llvm/Demangle/Demangle.h"
#include "llvm/IR/DebugInfoMetadata.h"
#include "llvm/IR/Metadata.h"

#include <llvm/IR/Attributes.h>
#include <llvm/IR/Instructions.h>
#include <vector>

class FunctionNode : public GraphNode {
public:
    FunctionNode(const llvm::Function *f, NodeManager *nodeMgr) :
        GraphNode(f, nodeMgr, NodeType::FUNCTION, f->getName().str(), {"Function"}) {

        if (std::string d = llvm::demangle(f->getName().str()); d != getName())
            addProperty(NodeProperty::TITLE, d);
    }

    void postInit(const llvm::Function *f) {
        // Functions are not instructions..but they can also get debug loc info:
        // ..just not using the same getDebugLoc API.
        llvm::DISubprogram *subprogram = f->getSubprogram();
        if (subprogram) {
            // !DISubprogram also includes the return type:
            if (llvm::DISubroutineType *type = subprogram->getType()) {
                llvm::DITypeRefArray typeArray = type->getTypeArray();
                addProperty(NodeProperty::RETURN_TYPE, LLVMDebugUtil::getTypeStrFromArray(typeArray, 0));
            }

            addProperties({
                {NodeProperty::DBG_FILE, subprogram->getFile()->getFilename().str()},
                {NodeProperty::DBG_LINE, std::to_string(subprogram->getLine())},
                {NodeProperty::LOC, LLVMDebugUtil::location(subprogram->getFilename(), subprogram->getLine())},
            });
        }

        // Attributes:
        const llvm::AttributeSet attrSet = f->getAttributes().getFnAttrs();

        for (const llvm::Attribute &attr : attrSet) {
            switch (attr.getKindAsEnum()) {
                case llvm::Attribute::AttrKind::AllocKind: {
                    llvm::AllocFnKind kind = attr.getAllocKind();

                    if ((unsigned int)(llvm::AllocFnKind::Alloc & kind) > 0) {
                        addProperty(NodeProperty::ALLOC_KIND, std::string_view("alloc"));
                    }
                    else if ((unsigned int)(llvm::AllocFnKind::Free & kind) > 0) {
                        addProperty(NodeProperty::ALLOC_KIND, std::string_view("free"));
                    }
                    else if ((unsigned int)(llvm::AllocFnKind::Realloc & kind) > 0) {
                        addProperty(NodeProperty::ALLOC_KIND, std::string_view("realloc"));
                    }
                    break;
                }

                case llvm::Attribute::AttrKind::Hot:
                case llvm::Attribute::AttrKind::Cold: {
                    std::string_view pathType = std::string_view(
                        attr.getKindAsEnum() == llvm::Attribute::AttrKind::Hot ? "hot" : "cold"
                    );
                    addProperty(NodeProperty::PATH_TYPE, pathType);
                    break;
                }
                default: break;
            }
        }

        // Parameters:
        _parameters.reserve(f->arg_size());
        for (size_t i=0; i < f->arg_size(); i++) {
            ParameterNode *parameter = &_nodeMgr->getOrCreateNode<ParameterNode>(f->args().begin() + i);
            parameter->setIndex(i);
            _parameters.push_back(parameter);
        }
    }

    /*
     * Returns the parameter associated with this function at the given index.
     * Will assert if i is out of range.
    */
    const ParameterNode& getParameter(unsigned int i) const {
        assert(i < _parameters.size() && "FunctionNode::getParameter: index out of range.");
        return *_parameters[i];
    }

    /*
     * Sets the return node and adds the corresponding edge.
    */
    void setReturn(const ReturnNode* returnNode) {
        addEdge(*returnNode, EdgeType::RETURNS);
        _return = returnNode;
    }

    /*
     * Returns the applicable return node for this function.
    */
    const ReturnNode& getReturn() const {
        return *_return;
    }

    void insertBlock(const BasicBlockNode* blockNode) {
        _blocks.push_back(blockNode);
    }

    /*
     * Returns all the blocks associated with this function:
    */
    const std::vector<const BasicBlockNode*>& getBlocks() const {
        return _blocks;
    }

    /*
     * Tracks a terminator node for this function.
    */
    void insertTerminator(const GraphNode *node) {
        assert(node->isTerminator() && "insertTerminator: node is not a terminator.");
        _terminators.push_back(node);
    }

    /*
     * Returns all possible terminators for this function.
    */
    const std::vector<const GraphNode*>& getTerminatorNodes() const {
        return _terminators;
    }

private:
    std::vector<const ParameterNode*> _parameters;
    std::vector<const BasicBlockNode*> _blocks;
    std::vector<const GraphNode*> _terminators;
    const ReturnNode* _return = nullptr;
};
