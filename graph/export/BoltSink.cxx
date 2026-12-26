#include "BoltSink.h"

void BoltSink::begin() {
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
    return true;
}

bool BoltSink::execute(const std::string &cypher, const std::vector<Properties> &rows) {
    return false;
}

bool BoltSink::schema(const std::string &label) {
    return false;
}