#include "GraphNode.h"
#include "graph/base/GraphInfo.h"
#include "graph/base/LLVMUtility.h"
#include "llvm/IR/DebugInfoMetadata.h"

GraphNode::GraphNode(
    const llvm::Value* value,
    NodeManager* nodeMgr,
    NodeType nodeType,
    std::string name,
    std::vector<std::string_view> labels
) :
    _id(nodeMgr->getNextID()),
    _value(value),
    _nodeMgr(nodeMgr),
    _nodeType(nodeType),
    _name(std::move(name)),
    _labels(std::move(labels))
{
    handleDebugMetadata();
}

void GraphNode::setNameAsDump() {
    if (!_value) return;

    std::string stream;
    llvm::raw_string_ostream os(stream);
    _value->print(os);

    _name = os.str();
}

void GraphNode::handleDebugMetadata() {
    // Only applicable to instructions:
    const llvm::Instruction *instr = llvm::dyn_cast<llvm::Instruction>(_value);
    if (!instr) return;

    const llvm::DebugLoc &loc = instr->getDebugLoc();
    handleDebugLocation(loc);
}

void GraphNode::handleDebugLocation(const llvm::DebugLoc &loc) {
    const llvm::DILocation *d = loc.get();
    if (!d) return;

    while (d->getInlinedAt())
        d = d->getInlinedAt();

    if (!d->getLine())
        return;

    addProperty(NodeProperty::LOC, LLVMDebugUtil::location(d));
    
    llvm::DIScope *scope = dyn_cast<llvm::DIScope>(loc.getScope());
    addProperties({
        {NodeProperty::DBG_FILE, d->getFilename().str()},
        {NodeProperty::DBG_LINE, std::to_string(d->getLine())},
        {NodeProperty::DBG_COLUMN, std::to_string(d->getColumn())},
    });
}

void GraphNode::addProperty(NodeProperty propId, StringType value) {
    _properties[propId] = std::move(value);
}

void GraphNode::addProperties(NodePropertyMapType&& properties) {
    _properties.merge(std::move(properties));
}

void GraphNode::addEdge(const GraphNode& end, EdgeType type, EdgePropertyMapType&& properties) {
    _edges.push_back(GraphEdge { this->getID(), end.getID(), type, std::move(properties) });
}

void GraphNode::addEdge(const GraphNode& end, EdgeType type) {
    _edges.push_back(GraphEdge { this->getID(), end.getID(), type, {}});
}

void GraphNode::addEdge(const llvm::Value* end, EdgeType type, EdgePropertyMapType&& properties) {
    GraphNode &endNode = _nodeMgr->getOrCreateNode(end);
    addEdge(endNode, type, std::move(properties));
}

void GraphNode::addEdge(const llvm::Value* end, EdgeType type) {
    GraphNode &endNode = _nodeMgr->getOrCreateNode(end);
    addEdge(endNode, type);
}

bool GraphNode::hasEdge(const GraphNode &end, EdgeType type) const {
    return std::any_of(_edges.begin(), _edges.end(), [&](const GraphEdge &e) {
        return e.end == end.getID() && e.type == type;
    });
}

void GraphNode::setName(std::string name) { _name = name; }

const std::string& GraphNode::getName() const { return _name; }
const unsigned int GraphNode::getID() const { return _id; }
const NodeLabelType& GraphNode::getLabels() const { return _labels; }
const NodePropertyMapType& GraphNode::getProperties() const { return _properties; }
const NodeEdgeType& GraphNode::getEdges() const { return _edges; }
const NodeType GraphNode::getNodeType() const { return _nodeType; }
const std::vector<GraphNode*>& GraphNode::getChildren() const { return _children; }
