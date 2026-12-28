#include "BoltSink.h"
#include "graph/export/GraphSink.h"
#include "util/Debug.h"
#include <set>

void BoltSink::begin() {
    execute("MATCH (n) DETACH DELETE n");
}

void BoltSink::node(llvm::StringRef label, llvm::StringRef id, const Properties &props) {
    Properties row{{"id", id.str()}};
    row.insert(row.end(), props.begin(), props.end());
    _nodes[label.str()].push_back(std::move(row));
}

void BoltSink::edge(llvm::StringRef type, llvm::StringRef fromLabel, llvm::StringRef from,
    llvm::StringRef toLabel, llvm::StringRef to, const Properties &props) {
    
    Properties row{{"from", from.str()}, {"to", to.str()}};
    row.insert(row.end(), props.begin(), props.end());
    _edges[{type.str(), fromLabel.str(), toLabel.str()}].push_back(std::move(row));
}

bool BoltSink::end() {
    for (const auto &[label, rows] : _nodes) {
        llvm::StringRef str = label;
        schema(str.split(":").first.str());
    }

    int batch = 5000;
    for (const auto &[label, rows] : _nodes) {
        for (size_t k=0; k < rows.size(); k += batch) {
            std::vector<Properties> part(rows.begin() + k,
                rows.begin() + std::min(rows.size(), k + batch));

            execute("UNWIND $rows AS r CREATE (n:" + labelsOf(label) +
                ") SET n = r RETURN count(n)", part);
        }
    }

    for (const auto &[key, rows] : _edges) {
        const auto &[type, fromLabel, toLabel] = key;
        for (size_t k=0; k < rows.size(); k += batch) {
            std::vector<Properties> part(rows.begin() + k,
                rows.begin() + std::min(rows.size(), k + batch));

            std::set<std::string> names;
            for (const Properties &r : part) {
                for (const auto &[n, v] : r)
                    if (n != "from" && n != "to")
                        names.insert(n);
            }

            std::string set;
            for (const std::string &n : names)
                set += (set.empty() ? " SET " : ", ") + std::string("e.") + n + " = r." + n;

            execute("UNWIND $rows AS r MATCH (a:" + fromLabel + " {id: r.from}) MATCH (b:" +
                toLabel + " {id: r.to}) CREATE (a)-[e:" + type + "]->(b)" + set + " RETURN count(e)", part);
        }
    }

    if (_valid)
        INFO("Successfully loaded graph into Neo4j.");
    else
        ERROR("Graph load failed:\n{}", _error);
    return _valid;
}

bool BoltSink::execute(const std::string &cypher, const std::vector<Properties> &rows) {
    if (!_valid)
        return false;

    int64_t code = -1;
    std::string err;
    if (!_bolt.run(cypher, rows, {}, code, err)) {
        _valid = false;
        _error = err + "\n in: " + cypher.substr(0, 200);
    }

    return _valid;
}

bool BoltSink::schema(const std::string &label) {
    if (!_schemaDone.insert(label).second)
        return _valid;

    return execute("CREATE CONSTRAINT " + label + "_id IF NOT EXISTS FOR (n:"
        + label + ") REQUIRE n.id IS UNIQUE");
}

std::string BoltSink::labelsOf(llvm::StringRef label) {
    llvm::SmallVector<llvm::StringRef, 2> parts;
    label.split(parts, ":");
    std::string out;
    for (llvm::StringRef p : parts)
        out += (out.empty() ? "`" : ":`") + p.str() + "`";
    return out;
}
