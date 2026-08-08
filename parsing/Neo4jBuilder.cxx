#include "Neo4jBuilder.h"
#include "graph/base/GraphInfo.h"
#include "graph/base/GraphNode.h"

#include <algorithm>
#include <iostream>
#include <sstream>

Neo4jBuilder::Neo4jBuilder(const std::string &username, const std::string &password) {
    neo4j_client_init();

    neo4j_config_t* config = neo4j_new_config();
    neo4j_config_set_username(config, username.c_str());
    neo4j_config_set_password(config, password.c_str());

    _connection = neo4j_connect(
        "bolt://localhost:7687",
        config,
        NEO4J_INSECURE
    );

    if (!_connection)
        std::cerr << "Failed to establish connection to Neo4j.\n";
    neo4j_config_free(config);
}

void Neo4jBuilder::persist(const NodeManager &nodeMgr) {
    if (!hasConnection()) return;
    clear();

    auto nodes = nodeMgr.getAllNodes();

    size_t numBatches = (nodes.size() + _batchSize - 1) / _batchSize;
    for (size_t batch = 0; batch < numBatches; batch++) {
        size_t start = batch * _batchSize;
        size_t end = std::min(start + _batchSize, nodes.size());

        std::ostringstream data;
        data << "[";

        for (size_t i = start; i < end; i++) {
            if (i > start) data << ",";
            auto labels = nodes[i]->getLabels();

            data << "{label: [";
            for (size_t j = 0; j < labels.size(); j++) {
                data << "'" << labels[j] << "'";
                if (j != (labels.size()-1))
                    data << ", ";
            }
            data << "],";

            for (auto &[propId, v] : nodes[i]->getProperties()) 
                data << node_property_string(propId) << ": '" << v << "', ";
            data << "name: 'todo'}";
        }
        data << "]";

        const std::string query = 
            "UNWIND " + data.str() + " AS row "
            "CALL apoc.create.node(row.label, apoc.map.removeKey(row, 'label')) "
            "YIELD node "
            "RETURN node";
        executeQuery(query);
    }
}

void Neo4jBuilder::executeQuery(const std::string &query) {
    neo4j_result_stream_t *result = neo4j_run(_connection, query.c_str(), neo4j_null);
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
