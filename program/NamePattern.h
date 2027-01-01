#pragma once

#include "llvm/ADT/StringRef.h"
#include "llvm/ADT/StringSet.h"
#include <string>
#include <vector>

class NamePattern {
public:
    NamePattern(llvm::StringRef entry) : _text(entry.str()) {
        llvm::StringRef s(_text);
        _prefix = s.consume_back("*");
        _literal = s.str();
    }

    bool matches(llvm::StringRef name) const {
        return _prefix ? name.starts_with(_literal) : name == _literal;
    }

    size_t specificity() const {
        return _literal.size();
    }

    bool exact() const {
        return !_prefix;
    }

private:
    std::string _text;
    std::string _literal;
    bool _prefix = false;
};

class NameSet {
public:
    void add(llvm::StringRef entry) {
        NamePattern np(entry);
        _patterns.push_back(std::move(np));
    }

    template <class T> void addAll(const T &entries) {
        for (const auto &e : entries)
            add(e);
    }

    bool matches(llvm::StringRef symbol, llvm::StringRef key) const {
        for (const NamePattern &np : _patterns) {
            if (np.matches(symbol) || np.matches(key))
                return true;
        }
        return false;
    }

    bool empty() const {
        return _exact.empty() && _patterns.empty();
    }

private:
    llvm::StringSet<> _exact;
    std::vector<NamePattern> _patterns;
};
