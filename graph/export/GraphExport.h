#pragma once

#include "analysis/AnalysisRun.h"
#include "graph/base/NodeManager.h"
#include "graph/export/BoltSink.h"
#include "graph/export/GraphSink.h"
#include "util/Debug.h"
#include "llvm/ADT/StringRef.h"
#include "llvm/IR/Function.h"
#include <variant>

typedef std::variant<std::monostate, int64_t, bool, std::string> PropValue;
typedef std::vector<std::pair<std::string, PropValue>> Properties;

struct GraphData {
    std::string prefix;
    Properties base;
    GraphSink &sink;

    void node(const std::string &labels, const std::string &key, Properties p={}) {
        p.insert(p.begin(), base.begin(), base.end());
        sink.node(labels, prefix + key, p);
    }

    void edge(llvm::StringRef type, llvm::StringRef fromLabel, const std::string &from,
        llvm::StringRef toLabel, const std::string &to, Properties p={}) {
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
    void createFFICrossings();
    void createMemoryLayer();
    void createThreadSyncLayer();
    void createRC11();
    void createRAFindings();
    void createDLFindings();

private:
    const Name getName(const GraphNode&) const;

    void toValue(llvm::StringRef type, llvm::StringRef fromLabel,
        const std::string &from, const llvm::Value *v, Properties props={});

    void toInstr(llvm::StringRef type, llvm::StringRef fromLabel,
        const std::string &from, uint32_t instr, Properties props={});

    void addCrossing(const char *type, uint32_t i, const llvm::Function &a,
        const llvm::Function &b, Properties props={});

    void addWitness(const Finding &f, const std::string &key);

    bool hasInstr(uint32_t instr) const;
    const Name* getNodeNameOf(const llvm::Value *v);
    Properties getFindingProps(const Finding &f, const char *kind) const;
    std::string locName(uint32_t loc) const;
    std::string getNodeLoc(const llvm::Value*) const;

private:
    const AnalysisRun &_analysis;
    NodeManager _nodeMgr;
    BoltSink _sink;

    GraphData _data{"", {}, _sink};
    std::vector<Name> _names;
    std::vector<std::string> _objNames;
};
