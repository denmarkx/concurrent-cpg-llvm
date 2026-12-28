#pragma once

#include "graph/export/GraphSink.h"
#include "graph/export/BoltTransport.h"
#include <map>
#include <unordered_set>
#include <vector>


class BoltSink : public GraphSink {
public:
    void begin() override;
    void node(llvm::StringRef label, llvm::StringRef id, const Properties &props) override;
    void edge(llvm::StringRef type, llvm::StringRef fromLabel, llvm::StringRef from,
        llvm::StringRef toLabel, llvm::StringRef to, const Properties &props) override;
    bool end() override;

private:
    bool execute(const std::string &cypher, const std::vector<Properties> &rows={});
    bool schema(const std::string &label);

    std::string labelsOf(llvm::StringRef label);

private:
    std::map<std::string, std::vector<Properties>> _nodes;
    std::map<std::tuple<std::string, std::string, std::string>, std::vector<Properties>> _edges;

    BoltTransport _bolt;

    bool _valid = true;
    std::string _error;
    std::unordered_set<std::string> _schemaDone;
};
