#pragma once

#include "program/Profile.h"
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

            if (depth == 0 && c == '<' && llvm::StringRef(out).starts_with("operator")) {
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
        DemangledKey k{ctxKey.empty() ? base : ctxKey + "::" + base, {}};
        return k;
    }

    inline void rewrite(const Profile &profile, std::string &name) {
        for (const auto &[o, n] : profile.rewrites) {
            size_t pos = name.find(o);
            if (pos != std::string::npos)
                name.replace(pos, o.length(), n);
        }
    }

    inline DemangledKey computeKey(const Profile &profile, llvm::StringRef name) {
        auto demangleKey = getItaniumKey(name);

        if (demangleKey)
            rewrite(profile, demangleKey->key);

        return *demangleKey;
    }
};
