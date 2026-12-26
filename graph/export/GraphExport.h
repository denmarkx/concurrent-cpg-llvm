#pragma once

#include "analysis/AnalysisRun.h"
#include "graph/base/NodeManager.h"
#include "graph/export/BoltSink.h"
#include "graph/export/GraphSink.h"
#include "util/Debug.h"
#include "llvm/ADT/StringRef.h"
#include <variant>

typedef std::variant<std::monostate, int64_t, bool, std::string> PropValue;
typedef std::vector<std::pair<std::string, PropValue>> Properties;

struct GraphData {
    std::string prefix;
    Properties base;
    GraphSink &sink;

    void node(const std::string &labels, const std::string &key, Properties p={}) {
        INFO("new node");
        p.insert(p.begin(), base.begin(), base.end());
        sink.node(labels, prefix + key, p);
    }

    void edge(llvm::StringRef type, llvm::StringRef fromLabel, const std::string &from,
        llvm::StringRef toLabel, const std::string &to, Properties p={}) {
        INFO("new edge");
        sink.edge(type, fromLabel, prefix + from, toLabel, prefix + to, p);
    }
};

struct Name {
    std::string label;
    std::string key;
};

class GraphExport {
public:
    GraphExport(const AnalysisRun &analysis) : _analysis(analysis) {};
    void exportGraph();

private:
    void createComponents();

    const Name getName(const GraphNode&) const;

private:
    const AnalysisRun &_analysis;
    NodeManager _nodeMgr;
    BoltSink _sink;
};
