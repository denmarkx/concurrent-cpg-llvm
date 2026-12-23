#pragma once

#include "llvm/Demangle/Demangle.h"
#include "llvm/ADT/StringRef.h"
#include "llvm/ADT/StringExtras.h"
#include <optional>
#include <string>

struct DemangledKey {
    std::string key;
    std::string generic;
};

namespace OperationKey {

    /*
     * Returns a string of some callable's type without the ref or const.
    */
    inline std::string getCleanType(llvm::StringRef s) {
        s = s.trim();
        s.consume_front("const ");

        while (s.consume_back("&") || s.consume_back(" const") || s.consume_back(" "))
            ;

        return s.str();
    }

    /*
     * Removes template argument lists (ie: std::atomic<int> -> std::atomic).
     * TODO: this is a bit..raw and i'd have to identify if the itanium abi 
     *       and the rust v0/legacy mangling system differ
     * TODO: how does itanium do lambdas?
    */
    inline std::string stripTemplate(llvm::StringRef s) {
        std::string out;
        int depth = 0;

        for (size_t i=0; i < s.size(); i++) {
            char c = s[i];

            if (depth == 0 && c == '<' && llvm::StringRef(out).ends_with("operator")) {
                out += c;
                continue;
            }

            if (c == '<' && (depth > 0 || (i > 0 && (isalnum((unsigned char)s[i-1]) || s[i-1] == '_' || s[i-1] == '>')))) {
                depth++;
                continue;
            }

            if (c == '>' && depth > 0) {
                depth--;
                continue;
            }

            if (depth == 0)
                out += c;
        }

        return out;
    }

    /*
     * Get's the first argument of a func template's arg list
     * ex: std::thread::thread<main::$0, void> -> main::$_0.
    */
    inline std::string getFirstTemplateArg(llvm::StringRef name, size_t ctxLen, llvm::StringRef base) {
        size_t open = name.find((base + "<").str(), ctxLen);
        if (open == llvm::StringRef::npos)
            return "";
        open += base.size();

        int depth = 0;
        for (size_t i=open+1; i < name.size(); i++) {
            char c = name[i];

            if (c == '<' || c == '(' || c == '[')
                depth++;
            else if ((c == '>' || c == ')' || c == ']') && depth > 0)
                depth--;
            else if ((c == ',' || c == '>') && depth == 0)
                return getCleanType(stripTemplate(name.slice(open + 1, i)));
        }

        return "";
    }

    inline std::string stripABITag(std::string s) {
        for (size_t at = s.find("[abi:"); at != std::string::npos; at = s.find("[abi:", at)) {
            size_t end = s.find("]", at);
            if (end == std::string::npos)
                break;
            s.erase(at, end - at + 1);
        }
        return s;
    }

    /*
     * 
    */
    inline std::optional<DemangledKey> getItaniumKey(llvm::StringRef mangled) {
        llvm::ItaniumPartialDemangler itanium;
        std::string symbol = mangled.str();

        if (itanium.partialDemangle(symbol.c_str()) || !itanium.isFunction())
            return std::nullopt;

        auto take = [](char *p) {
            std::string r = p ? p : "";
            std::free(p);
            return r;
        };

        std::string ctx = stripABITag(take(itanium.getFunctionDeclContextName(nullptr, nullptr)));
        std::string base = stripABITag(take(itanium.getFunctionBaseName(nullptr, nullptr)));
        std::string name = stripABITag(take(itanium.getFunctionName(nullptr, nullptr)));

        std::string ctxKey = stripTemplate(ctx);
        DemangledKey k{ctxKey.empty() ? base : ctxKey + "::" + base, getFirstTemplateArg(name, ctx.size(), base)};
        return k;
    }

    inline void rewrite(const std::vector<std::pair<std::string, std::string>> &rewrites, std::string &name) {
        for (const auto &[o, n] : rewrites) {
            if (o.empty())
                continue;

            for (size_t pos = name.find(o); pos != std::string::npos; pos = name.find(o, pos+n.length()))
                name.replace(pos, o.length(), n);
        }
    }

    enum class Mangling : uint8_t {
        NONE,
        ITANIUM,
        RUST
    };

    inline Mangling getManglingType(llvm::StringRef s) {
        if (s.starts_with("_R"))
            return Mangling::RUST;

        // non-v0 rust is _ZN...17h<16 hex>E.
        if (s.starts_with("_ZN") && s.ends_with("E") && s.size() > 23) {
            // but since that's kinda like itanium, we check for the hex
            llvm::StringRef h = s.drop_back(1).take_back(19);
            if (h.starts_with("17h") && llvm::all_of(h.drop_front(3), [](char c) { return llvm::isHexDigit(c);}))
                return Mangling::RUST;
        }

        if (s.starts_with("_Z"))
            return Mangling::ITANIUM;

        return Mangling::NONE;
    }

    /*
     * Taken from LLVM's demangling scheme, removes <...> group.
    */
    inline std::string stripGenerics(llvm::StringRef s, std::string &generic) {
        std::string out;
        int depth = 0;
        size_t argStart = 0;
        bool firstDone = false;
        for (size_t i = 0; i < s.size(); i++) {
            char c = s[i];
            if (c == '<') {
                bool opensGenerics = i > 0 && (s[i - 1] == ':' || isalnum((unsigned char)s[i - 1]) || s[i - 1] == '_');
                if (depth > 0 || opensGenerics) {
                    if (depth == 0) argStart = i + 1;
                    depth++;
                    continue;
                }
            } else if (c == '>' && depth > 0) {
                if (--depth == 0 && !firstDone) {
                    llvm::StringRef inner = s.slice(argStart, i);
                    int d = 0;
                    size_t cut = inner.size();
                    for (size_t k = 0; k < inner.size(); k++) {
                        if (inner[k] == '<' || inner[k] == '(') d++;
                        else if (inner[k] == '>' || inner[k] == ')') d--;
                        else if (inner[k] == ',' && d == 0) { cut = k; break; }
                    }
                    generic = inner.substr(0, cut).trim().str();
                    firstDone = true;
                }
                continue;
            } else if (c == '(' && depth == 0 && llvm::StringRef(out).ends_with("operator") &&
                       i + 1 < s.size() && s[i + 1] == ')') {
                out += "()";
                i++;
                continue;
            } else if (c == '(' && depth == 0 && i > 0 && s[i - 1] != ' ') {
                break;
            }
            if (depth == 0) out += c;
        }

        while (llvm::StringRef(out).ends_with("::")) out.resize(out.size() - 2);
        if (!out.empty() && out[0] != '<')
            if (size_t sp = out.rfind(' '); sp != std::string::npos)
                out = out.substr(sp + 1);
        return out;
    }

    inline DemangledKey getRustKey(llvm::StringRef mangled) {
        std::string d = llvm::demangle(mangled.str());
        if (d == mangled)
            return {mangled.str(), ""};

        // legacy needs the hash removed
        if (getManglingType(mangled) == Mangling::RUST &&
            mangled.starts_with("_ZN") &&
            d.size() > 19 &&
            d.compare(d.size() - 19, 3, "::h") == 0) {
            d.resize(d.size()-19);
        }

        std::string generic;
        std::string key = stripGenerics(d, generic);
        return {key, generic};
    }

    inline DemangledKey computeKey(llvm::StringRef name) {
        switch (getManglingType(name)) {
            case Mangling::RUST:
                return getRustKey(name);
            case Mangling::ITANIUM:
                if (auto k = getItaniumKey(name))
                    return *k;
                return getRustKey(name);
            case Mangling::NONE:
                break;
        }
        return {name.str(), ""};
    }
};
