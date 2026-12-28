#include "BoltTransport.h"
#include "util/Debug.h"
#include <neo4j-client.h>
#include <cerrno>

BoltTransport::BoltTransport() {
    neo4j_client_init();
    neo4j_config_t *cfg = neo4j_new_config();
    neo4j_config_set_username(cfg, "neo4j");
    neo4j_config_set_password(cfg, "00000000");
    _c = neo4j_connect("bolt://localhost:7687", cfg, NEO4J_INSECURE); // TODO
    if (!_c)
        ERROR("Could not connect to Neo4j.");
    neo4j_config_free(cfg);
}

bool BoltTransport::run(const std::string &cypher, const std::vector<Properties> &rows,
    const Properties &params, int64_t &result, std::string &error) {

    std::vector<std::vector<neo4j_map_entry_t>> maps(rows.size());
    std::vector<neo4j_value_t> list;
    list.reserve(rows.size());

    for (size_t k=0; k < rows.size(); k++) {
        for (const auto &[name, v] : rows[k]) {
            maps[k].push_back(neo4j_map_kentry(
                neo4j_ustring(name.data(), unsigned(name.size())), value(v)));
        }
        list.push_back(neo4j_map(maps[k].data(), unsigned(maps[k].size())));
    }

    std::vector<neo4j_map_entry_t> top;
    top.push_back(neo4j_map_entry("rows", neo4j_list(list.data(), unsigned(list.size()))));
    neo4j_value_t map = neo4j_map(top.data(), unsigned(top.size()));
    
    neo4j_result_stream_t *res = neo4j_run(_c, cypher.c_str(), map);

    if (!res) {
        error = getLastError();
        return false;
    }

    if (int code = neo4j_check_failure(res); code != 0) {
        error = code == NEO4J_STATEMENT_EVALUATION_FAILED ?
            neo4j_error_message(res) :
            getLastError();

        neo4j_close_results(res);
        return false;
    }

    neo4j_close_results(res);
    return true;
}

neo4j_value_t BoltTransport::value(const PropValue &v) {
    if (auto *x = std::get_if<int64_t>(&v)) return neo4j_int(*x);
    if (auto *x = std::get_if<bool>(&v)) return neo4j_bool(*x);
    if (auto *x = std::get_if<std::string>(&v)) return neo4j_ustring(x->data(), unsigned(x->size()));
    return neo4j_null;
}

std::string BoltTransport::getLastError() const {
    char buf[256];
    return neo4j_strerror(errno, buf, sizeof buf);
}
