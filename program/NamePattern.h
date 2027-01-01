#pragma once

#include "util/Debug.h"
#include "llvm/ADT/StringRef.h"
#include "llvm/ADT/StringSet.h"
#include "llvm/Support/Regex.h"
#include <string>
#include <vector>

class NamePattern {
public:
    NamePattern(llvm::StringRef entry) : _text(entry.str()) {
        size_t i = 0;
        bool special = false;
        std::string re = "^" + parse(entry, i, 0, special);
        if (i < entry.size()) {
            _invalid = true;
            WARN("Could not parse profile entry: {}", entry);
            return;
        }

        // special is just strs that use glob-like syntax
        // which we convert to regex via parse
        if (special) {
            _re = std::make_shared<llvm::Regex>(re + "$");

            std::string err;
            if (!_re->isValid(err)) {
                WARN("Could not parse profile entry: {}\n{}", entry, err);
                _invalid = true;
            }
        }
    }

    bool matches(llvm::StringRef name) const {
        return _re ? _re->match(name) : name == _literal;
    }

    size_t specificity() const {
        return _specificity;
    }

    bool exact() const {
        return !_re;
    }

    bool invalid() const {
        return _invalid;
    }

    const std::string &literal() const {
        return _literal;
    }

private:
    std::string parse(llvm::StringRef entry, size_t &i, int depth, bool &special) {
        std::string out;

        // lightly following Java's glob spec
        while (i < entry.size()) {
            char c = entry[i];
            if (depth && (c == '}' || c == ','))
                return out;
            if (!depth && (c == '}' || c == ','))
                return out;
            i++;

            if (c == '*') {
                out += ".*";
                special = true;
                continue;
            }

            if (c == '{') { // {a,b} = a or b
                special = true;
                std::vector<std::string> alts;
                bool empty = false;

                while (true) {
                    std::string alt = parse(entry, i, depth+1, special);
                    if (alt.empty()) {
                        empty = true;
                    } else {
                        alts.push_back(alt);
                    }

                    if (entry[i++] == '}')
                        break; // comma will continue (see base case)
                }

                std::string g;

                // turning {x,y} to x|y for regex 
                for (size_t k=0; k < alts.size(); k++)
                    g += (k ? "|": "") + alts[k];
                if (!alts.empty())
                    out += "(" + g + ")" + (empty ? "?" : "");
                continue;
            }

            if (c == '\\' && i < entry.size())
                c = entry[i++];

            _literal += c;
            if (!depth)
                _specificity++;

            out += llvm::Regex::escape(llvm::StringRef(&c, 1));
        }

        return out;
    }

private:
    std::string _text;
    std::string _literal;
    size_t _specificity = 0;
    bool _prefix = false;
    bool _invalid = false;

    std::shared_ptr<llvm::Regex> _re;
};

class NameSet {
public:
    void add(llvm::StringRef entry) {
        NamePattern np(entry);

        if (np.invalid())
            return;

        if (np.exact()) {
            _exact.insert(np.literal());
        } else {
            _patterns.push_back(std::move(np));
        }
    }

    template <class T> void addAll(const T &entries) {
        for (const auto &e : entries) 
            add(e);
    }

    bool matches(llvm::StringRef symbol, llvm::StringRef key) const {
        if (_exact.contains(symbol) || _exact.contains(key))
            return true;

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
