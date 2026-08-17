#include "Neo4jBuilder.h"

#include "parsing/Neo4jThreadPool.h"
#include "graph/base/GraphEdge.h"
#include "graph/base/GraphNode.h"
#include "subgraph/Subgraph.h"
#include "subgraph/SubgraphManager.h"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <vector>
#include <span>

Neo4jBuilder::Neo4jBuilder(const std::string username, const std::string password) : 
    _username(std::move(username)), _password(std::move(password))
{
    neo4j_client_init();

    _config = neo4j_new_config();
    neo4j_config_set_username(_config, _username.c_str());
    neo4j_config_set_password(_config, _password.c_str());

    _connection = newConnnection(_config);

    if (!_connection)
        std::cerr << "Failed to establish connection to Neo4j.\n";
}

/*
 * Creates a new connection instance usin the same config as made in instantiation.
 * Must be properly freed once done with connection.
*/
neo4j_connection_t* Neo4jBuilder::newConnnection(neo4j_config_t *config) {
    return neo4j_connect(
        "bolt://localhost:7687",
        config,
        NEO4J_INSECURE
    );
}

void Neo4jBuilder::persistNodeBatch(NodeSpanType nodes) {
    neo4j_connection_t *threadConnection = newConnnection(_config);
    if (!threadConnection) {
        std::cerr << "nodeWorker: could not persist nodes; connection failed.\n";
        return;
    }

    std::ostringstream data;
    data << "[";

    for (size_t i=0; i < nodes.size(); i++) {
        if (i > 0) data << ",";
        data << "{id: '" << nodes[i]->getID() << "', ";

        auto labels = nodes[i]->getLabels();
        data << "label: [";
        for (size_t j = 0; j < labels.size(); j++) {
            data << "'" << labels[j] << "'";
            if (j != (labels.size()-1))
                data << ", ";
        }
        data << "],";

        for (auto &[propId, v] : nodes[i]->getProperties())  {
            data << parseKey(node_property_string(propId)) << ": '";
            data << escapeCypherString(toStringView(v)) << "', ";
        }

        data << "name: '" << escapeCypherString(nodes[i]->getName()) << "'}";
    }
    data << "]";

    const std::string query = 
        "UNWIND " + data.str() + " AS row "
        "CALL apoc.create.node(row.label, apoc.map.removeKey(row, 'label')) "
        "YIELD node "
        "RETURN node";

    executeQuery(query, threadConnection);
    neo4j_close(threadConnection);
}

void Neo4jBuilder::persistEdgeBatch(EdgeSpanType edges) {
    neo4j_connection_t *threadConnection = newConnnection(_config);
    if (!threadConnection) {
        std::cerr << "edgeWorker: could not persist nodes; connection failed.\n";
        return;
    }

    std::ostringstream data;
    data << "[";

    for (size_t i=0; i < edges.size(); i++) {
        if (i > 0) data << ",";

        const GraphEdge* edge = edges[i];
        data
            << "{"
            << "from:'" << edge->start << "',"
            << "type:'" << edge_type_string(edge->type) << "',"
            << "to:'" << edge->end << "',";

        data <<  "props:{";

        int j = 0;
        for (auto &[propId, v] : edge->properties) {
            data << parseKey(edge_property_string(propId)) << ": '" << escapeCypherString(toStringView(v)) << "'";
            if (j != edge->properties.size()-1)
                data << ", ";
        }

        data << "}}";
    }

    data << "]";

    const std::string query = 
        "UNWIND " + data.str() + " AS row "
        "MATCH (a {id: row.from}), (b {id: row.to}) "
        "CALL apoc.create.relationship(a, row.type, row.props, b)"
        "YIELD rel "
        "RETURN count(rel)";

    executeQuery(query, threadConnection);
    neo4j_close(threadConnection);
}

void Neo4jBuilder::persist(NodeManager &nodeMgr, SubgraphManager &subgraphMgr) {
    if (!hasConnection()) return;
    clear();
    llvm::errs() << "hello\n";

    Neo4jThreadPool pool;

    /*
     * Nodes
    */
    const std::vector<const GraphNode*>& nodes = nodeMgr.getAllNodes();

    size_t numBatches = (nodes.size() + _batchSize - 1) / _batchSize;
    for (size_t batch = 0; batch < numBatches; batch++) {
        size_t start = batch * _batchSize;
        size_t end = std::min(start + _batchSize, nodes.size());

        NodeSpanType nodeBatch(nodes.begin() + start, nodes.begin() + end);
        pool.enqueue([this, nodeBatch]{ persistNodeBatch(nodeBatch); });
    }

    pool.wait();

    /*
     * Edges
    */

    // We keep a running list of edges with respect to the main graph
    // to avoid having the NM be responsible for it.
    std::vector<const GraphEdge*> edges;

    for (const auto &node : nodes)
        for (const auto &edge : node->getEdges())
            // SAFETY: It's ok to do this because GraphNode::_edges won't be mutated at this point
            // ..and the NM (and by extension, nodes) is still alive.
            edges.push_back(&edge);

    auto subgraphEdges = subgraphMgr.getAllEdgesOfType(SubgraphType::CONTROL_FLOW);
    edges.insert(edges.end(), subgraphEdges.begin(), subgraphEdges.end());

    size_t numEdgeBatches = (edges.size() + _batchSize - 1) / _batchSize;
    llvm::errs() << numEdgeBatches << "\n";
    for (size_t batch = 0; batch < numEdgeBatches; batch++) {
        size_t start = batch * _batchSize;
        size_t end = std::min(start + _batchSize, edges.size());

        EdgeSpanType edgeBatch(edges.begin() + start, edges.begin() + end);
        llvm::errs() << edgeBatch.size() << "\n";
        pool.enqueue([this, edgeBatch]{ persistEdgeBatch(edgeBatch); });
    }

    pool.wait();
}

/*
 * Executes the given query using a connection. If connection is not given,
 * it defaults to the member connection created during initialization.
*/
void Neo4jBuilder::executeQuery(const std::string &query, neo4j_connection_t *connection) {
    neo4j_result_stream_t *result = neo4j_run(
        (connection == nullptr) ? _connection : connection,
        query.c_str(),
        neo4j_null
    );

    if (neo4j_check_failure(result)) {
        std::cerr << "\nFailed to execute query:\n";
        std::cerr << neo4j_error_message(result) << "\n";
    }
    neo4j_close_results(result);
}

inline void Neo4jBuilder::createIndex() {
    executeQuery("CREATE INDEX IF NOT EXISTS FOR (n) ON (n.id)");
}

inline void Neo4jBuilder::clear() {
    executeQuery("MATCH (n) DETACH DELETE n");
}

inline bool Neo4jBuilder::hasConnection() const {
    return _connection != nullptr;
}

inline std::string Neo4jBuilder::escapeCypherString(const std::string_view s) {
    std::string out;
    out.reserve(s.size());

    for (char c : s) {
        if (c == '\'')
            out += "\\'";
        else if (c == '\\')
            out += "\\\\";
        else
            out += c;
    }

    return out;
}

inline std::string Neo4jBuilder::parseKey(std::string_view key) {
    std::string parsedKey = "";
    std::copy_if(key.begin(), key.end(),
        std::back_inserter(parsedKey),
        [](unsigned char c){ return std::isalnum(c) || c == '_'; });
    return parsedKey;
}
