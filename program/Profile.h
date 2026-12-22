#pragma once

#include "llvm/ADT/StringRef.h"
#include "llvm/ADT/StringSwitch.h"
#include "llvm/Support/raw_ostream.h"
#include <yaml-cpp/yaml.h>

#include <cstdint>
#include <utility>
#include <vector>

enum class Language : uint8_t {
    UNKNOWN,
    C,
    CXX,
    RUST,
};

struct Profile {
    Language lang;
    std::vector<std::pair<std::string, std::string>> rewrites;
    std::vector<std::string> inlines;

    Profile(std::string language, const YAML::Node &nodes) {
        lang = llvm::StringSwitch<Language>(language)
            .Case("c", Language::C)
            .Case("cxx", Language::CXX)
            .Case("rust", Language::RUST)
            .Default(Language::UNKNOWN);
        assert(lang != Language::UNKNOWN);

        for (const YAML::Node &n : nodes) {
            std::string from = n["from"].as<std::string>();
            std::string to = n["to"].as<std::string>();
            llvm::errs() << from << " -> " << to << "\n";
            rewrites.push_back({from, to});
        }
    }
};
