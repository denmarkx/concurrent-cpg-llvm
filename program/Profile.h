#pragma once

#include "program/LanguageUtils.h"
#include "llvm/ADT/StringRef.h"
#include "llvm/ADT/StringSwitch.h"
#include "llvm/IR/Function.h"
#include "llvm/Support/raw_ostream.h"
#include <yaml-cpp/yaml.h>

#include <cstdint>
#include <utility>
#include <vector>

struct Profile {
    Language lang;
    ClosureRule closure = ClosureRule::NONE;
    std::vector<std::pair<std::string, std::string>> rewrites;
    std::vector<std::string> inlines;
    std::vector<std::string> allocators;

    Profile(std::string language, std::string _closure, const YAML::Node &nodes) {
        lang = llvm::StringSwitch<Language>(language)
            .Case("c", Language::C)
            .Case("cxx", Language::CXX)
            .Case("rust", Language::RUST)
            .Default(Language::UNKNOWN);
        assert(lang != Language::UNKNOWN);

        closure = llvm::StringSwitch<ClosureRule>(_closure)
            .Case("exact", ClosureRule::EXACT)
            .Case("call_operator", ClosureRule::CALL_OPERATOR)
            .Default(ClosureRule::NONE);

        for (const YAML::Node &n : nodes) {
            std::string from = n["from"].as<std::string>();
            std::string to = n["to"].as<std::string>();
            llvm::errs() << from << " -> " << to << "\n";
            rewrites.push_back({from, to});
        }
    }
};
