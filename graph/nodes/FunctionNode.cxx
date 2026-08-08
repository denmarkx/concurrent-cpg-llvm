#include "graph/nodes/FunctionNode.h"
#include "graph/base/GraphInfo.h"

FunctionNode::FunctionNode(const llvm::Function *f, NodeManager* nodeMgr) 
    : GraphNode(f, nodeMgr, NodeType::FUNCTION, f->getName().str(), {"Function"}) {

    addProperty(NodeProperty::RETURN_TYPE, "test");
    addProperties({
        {NodeProperty::TYPE, "type test"},
    });
    addEdge(this, EdgeType::TEST);
}
