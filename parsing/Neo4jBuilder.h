#pragma once

#include "graph/base/NodeManager.h"
#include "graph/base/GraphEdge.h"
#include "llvm/Pass.h"

#include <neo4j-client.h>
#include <string>
#include <span>

class Neo4jBuilder : public llvm::ImmutablePass {
public:
    Neo4jBuilder(const std::string username, const std::string password, NodeManager& nodeMgr);
    bool doInitialization(llvm::Module&) override;
    inline bool hasConnection() const;
    // void persist(const NodeManager&);

public:
    static char ID;

private:
    typedef std::span<const GraphNode* const> NodeSpanType;
    typedef std::span<const GraphEdge* const> EdgeSpanType;

    void persistNodeBatch(NodeSpanType);
    void persistEdgeBatch(EdgeSpanType);

    neo4j_connection_t* newConnnection(neo4j_config_t*);

    inline void executeQuery(const std::string &query, neo4j_connection_t *connection = nullptr);
    inline void createIndex();
    inline void clear();

    inline std::string escapeCypherString(const std::string_view s);
    inline std::string parseKey(std::string_view key);

private:
    neo4j_connection_t *_connection;
    neo4j_config_t *_config;
    const size_t _batchSize = 1000;
    NodeManager &_nodeMgr;

    std::string _username;
    std::string _password;
};
