#include "graph/export/GraphSink.h"
#include <neo4j-client.h>

class BoltTransport {
public:
    BoltTransport();
    bool run(const std::string &cypher, const std::vector<Properties> &rows,
        const Properties &params, int64_t &result, std::string &error);

private:
    neo4j_value_t value(const PropValue &v);
    std::string getLastError() const;

private:
    struct neo4j_connection *_c = nullptr;
    std::string _error;
};