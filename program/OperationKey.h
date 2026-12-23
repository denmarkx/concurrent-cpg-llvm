#pragma once

#include "llvm/Demangle/Demangle.h"
#include "llvm/ADT/StringRef.h"
#include "llvm/IR/Function.h"
#include <optional>
#include <string>

struct DemangledKey {
    std::string key;
    std::string generic;
};

namespace OperationKey {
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
                return stripTemplate(name.slice(open + 1, i).trim());
        }

        return "";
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

        std::string ctx = take(itanium.getFunctionDeclContextName(nullptr, nullptr));
        std::string base = take(itanium.getFunctionBaseName(nullptr, nullptr));
        std::string name = take(itanium.getFunctionName(nullptr, nullptr));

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

    inline DemangledKey computeKey(llvm::StringRef name) {
        auto demangleKey = getItaniumKey(name);

        if (!demangleKey)
            return {name.str(), ""};

        return *demangleKey;
    }
};
