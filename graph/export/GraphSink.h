#pragma once

#include "llvm/ADT/StringRef.h"
#include <variant>
#include <vector>

typedef std::variant<std::monostate, int64_t, bool, std::string> PropValue;
typedef std::vector<std::pair<std::string, PropValue>> Properties;

class GraphSink {
public:
    virtual void begin() = 0;
    virtual void node(llvm::StringRef label, llvm::StringRef id, const Properties &props) = 0;
    virtual void edge(llvm::StringRef type, llvm::StringRef fromLabel, llvm::StringRef from,
        llvm::StringRef toLabel, llvm::StringRef to, const Properties &props) = 0;
    virtual bool end() = 0;
};