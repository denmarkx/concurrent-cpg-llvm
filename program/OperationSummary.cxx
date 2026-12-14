#include "OperationSummary.h"
#include "llvm/IR/Function.h"

#include <optional>
#include <yaml-cpp/yaml.h>

OperationIndex::OperationIndex(std::string file) {
    YAML::Node data = YAML::LoadFile(file);
    for (const auto &x : data) {
        unsigned int event = x["event"].as<unsigned int>();

        Operation summary{
            x["symbol"].as<std::string>(),
            static_cast<Event>(event),
        };

        // Symbol and event should always be the first two.
        for (auto it = std::next(x.begin(), 2); it != x.end(); it++) {
            auto role = role_from_str(it->first.as<std::string>());
            assert(role != std::nullopt);

            uint8_t idx = it->second.as<uint8_t>();
            summary.roles[size_t(*role)] = {ArgRef{idx, std::nullopt}};
        }

        _operations[summary.symbol] = summary;
    }
}

const Operation* OperationIndex::lookup(const llvm::Function &f) const {
    // In-order, we'll have to check:
    //  a. exact symbol
    //  b. Itanium-demangled (TODO)
    //  c. Rust summary key (TODO)
    // im pretty sure we also have to account for __imp_ and
    // i think 32-bit targets suffix with something.

    auto it = _operations.find(f.getName());
    return it != _operations.end() ? &it->second : nullptr;
}
