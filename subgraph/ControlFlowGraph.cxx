#include "ControlFlowGraph.h"
#include "graph/base/GraphEdge.h"
#include "graph/base/GraphInfo.h"
#include "graph/base/GraphNode.h"
#include "graph/nodes/BranchNode.h"
#include "graph/nodes/CallBaseNode.h"
#include "graph/nodes/FunctionNode.h"
#include "graph/nodes/InvokeNode.h"
#include "graph/nodes/SwitchNode.h"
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

/*
 * <block> -> <first instr>
*/
void ControlFlowGraph::visitBlock(const BasicBlockNode &block) {
    const std::vector<const GraphNode*> nodes = block.getInstructions();

    if (nodes.size() >= 1)
        addEdge(block, *nodes.at(0));

    const GraphNode *previous = nullptr;
    for (const GraphNode *node : nodes) {
        visitInstruction(previous, *node);
        previous = node;
    }
}

/*
 * <previous instr> -> <current instr>
 *   <Call/Invoke> -(CFG CALL)-> <function node>
 *   <Invoke> -(CFG DEFAULT)-> <successor>
 *   <Invoke> -(CFG UNWIND)-> <unwind block>
 *   <Conditional Br> -(CFG COND_TRUE)-> <true path>
 *   <Conditional Br> -(CFG COND_FALSE)-> <false path>
 *   <Switch> -(CFG SWITCH)-> <successor>
 *
 * In the event that the previous instruction was a call/invoke,
 * the current instruction is replaced as that function's terminator.
*/
void ControlFlowGraph::visitInstruction(const GraphNode *previous, const GraphNode &node) {
    switch(node.getNodeType()) {
        // <Call/Invoke> -(CFG CALL)-> <function node>
        // <Invoke> -(CFG DEFAULT)-> <successor>
        // <Invoke> -(CFG UNWIND)-> <unwind block>
        case NodeType::INVOKE:
        case NodeType::CALL: {
            const CallBaseNode *call = dynamic_cast<const CallBaseNode*>(&node);
            addEdge(node, *call->getCalleeNode(), CFGEdgeProperty::CFG_CALL);

            if (node.getNodeType() == NodeType::INVOKE) {
                const InvokeNode *invoke = dynamic_cast<const InvokeNode*>(&node);
                addEdge(node, invoke->getNormalNode());
                addEdge(node, invoke->getUnwindNode(), CFGEdgeProperty::CFG_UNWIND);
            }
            break;
        }

        // <Conditional Br> -(CFG COND_TRUE)-> <true path>
        // <Conditional Br> -(CFG COND_FALSE)-> <false path>
        // <Unconditional Br> -(CFG DEFAULT)-> <successor block>
        case NodeType::BRANCH: {
            const BranchNode *branch = dynamic_cast<const BranchNode*>(&node);
            auto successors = branch->getSuccessors();
            if (branch->isConditional()) {
                addEdge(node, *successors[0], CFGEdgeProperty::CFG_FALSE_PATH);
                addEdge(node, *successors[1], CFGEdgeProperty::CFG_TRUE_PATH);
            } else
                addEdge(node, *successors[0], CFGEdgeProperty::CFG_DEFAULT);
            break;
        }

        // <Switch> -(CFG SWITCH)-> <successor>
        case NodeType::SWITCH: {
            const SwitchNode *switchNode = dynamic_cast<const SwitchNode*>(&node);
            for (const auto &successor: switchNode->getSuccessors()) {
                addEdge(node, *successor, CFGEdgeProperty::CFG_SWITCH);
            }
        }

        default: break;
    }

    if (previous) {
        if (previous->getNodeType() == NodeType::CALL) {
            // <previous call> -(CFG TERMINATOR)-> <callee's terminators>
            if (const CallBaseNode *call = dynamic_cast<const CallBaseNode*>(previous)) {
                if (const FunctionNode *function = dynamic_cast<const FunctionNode*>(call->getCalleeNode())) {
                    for (const auto &termNode : function->getTerminatorNodes()) {
                        addEdge(*previous, *termNode, CFGEdgeProperty::CFG_TERMINATOR);

                        // From that terminator, we go to the current successor.
                        addEdge(*termNode, node);
                    }
                }
            }
            return;
        }

        // <previous instr> -> <current instr>
        addEdge(*previous, node);
    }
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

static llvm::RegisterPass<ControlFlowGraph> X(" cfg", "ControlFlowGraph", true, true);
