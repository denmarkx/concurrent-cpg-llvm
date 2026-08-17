#include "ControlFlowGraph.h"
#include "graph/base/GraphEdge.h"
#include "graph/base/GraphInfo.h"
#include "parsing/GraphParserPass.h"

bool ControlFlowGraph::runOnModule(llvm::Module&) {
    for (const FunctionNode *node :  _nodeMgr.getAllNodesOfType<FunctionNode>())
        visitFunction(*node);
    return false;
}

/*
 * <func> --> <entry block>
*/
void ControlFlowGraph::visitFunction(const FunctionNode &node) {
    const std::vector<const BasicBlockNode*> blocks = node.getBlocks();

    if (blocks.size() >= 1)
        addEdge(node, *blocks.at(0));

    for (const BasicBlockNode *block : blocks)
        visitBlock(*block);
}

void ControlFlowGraph::visitBlock(const BasicBlockNode &block) {
}

void ControlFlowGraph::addEdge(const GraphNode &start, const GraphNode &end, CFGEdgeProperty property) {
    // TODO: I don't really think we need to do new for edges.
    const GraphEdge *edge = new GraphEdge {
        start.getID(),
        end.getID(),
        EdgeType::CFG, 
        {{ EdgeProperty::CFG_TYPE, cfg_property_string(property)}}
    };

    insertEdge(edge);
}

void ControlFlowGraph::getAnalysisUsage(llvm::AnalysisUsage &AU) const {
    AU.addRequired<GraphParserPass>();
    AU.setPreservesAll();
}

static llvm::RegisterPass<ControlFlowGraph> X("cfg", "ControlFlowGraph", true, true);
