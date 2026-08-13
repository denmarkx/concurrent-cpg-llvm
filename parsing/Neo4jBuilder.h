#pragma once

#include "graph/base/NodeManager.h"

#include <neo4j-client.h>
#include <string>

class Neo4jBuilder {
public:
    Neo4jBuilder(const std::string &username, const std::string &password);
    inline bool hasConnection() const;
    void persist(const NodeManager&);

private:
    void executeQuery(const std::string &query);

    inline void createIndex();
    inline void clear();

    inline std::string escapeCypherString(const std::string_view s);
    inline std::string parseKey(std::string_view key);

private:
    neo4j_connection_t *_connection;
    const size_t _batchSize = 1000;
};
