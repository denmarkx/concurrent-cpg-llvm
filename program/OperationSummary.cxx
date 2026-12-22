#include "OperationSummary.h"
#include "program/OperationKey.h"
#include "program/ProgramAnalysis.h"
#include "llvm/ADT/StringRef.h"
#include "llvm/IR/Argument.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/InstIterator.h"
#include "llvm/IR/InstrTypes.h"

#include <optional>
#include <yaml-cpp/yaml.h>

OperationIndex::OperationIndex(const std::string& profile, const ProgramAnalysis &P) : _p(P) {
    std::filesystem::path path(profile);
    loadProfile(path / "profile.yaml");
    loadOperations(path / "operations.yaml");
}

void OperationIndex::loadProfile(std::filesystem::path path) {
    YAML::Node data = YAML::LoadFile(path);

    std::string language = data["language"].as<std::string>();
    _profile.emplace(Profile{language, data["rewrites"]});
}

void OperationIndex::loadOperations(std::filesystem::path path) {
    YAML::Node data = YAML::LoadFile(path);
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
            ArgRef argRef{idx, std::nullopt};

            if (*role == Role::VALUE)
                argRef.constant = it->second.as<int64_t>();

            summary.roles[size_t(*role)] = argRef;
        }
        llvm::errs() << "symbol = " << summary.symbol << "\n";
        _operations[summary.symbol] = summary;
    }

    promoteWrappers();
}

const Operation* OperationIndex::lookup(const llvm::Function &f) const {
    // In-order, we'll have to check:
    //  a. exact symbol
    //  b. Itanium-demangled (TODO)
    //  c. Rust summary key (TODO)
    // im pretty sure we also have to account for __imp_ and
    // i think 32-bit targets suffix with something.

    llvm::StringRef symbol = f.getName();
    if (symbol.consume_front("\1")) {
        if (char prefix = f.getParent()->getDataLayout().getGlobalPrefix())
            symbol.consume_front(llvm::StringRef(&prefix, 1));
        symbol = symbol.take_until([](char c) { return c == '$'; });
    }

    // a. exact symbol
    if (auto it = _operations.find(symbol); it != _operations.end())
        return &it->second;

    // b. language-specific demangle (TODO: only supports itanium rn)
    DemangledKey k = OperationKey::computeKey(*_profile, symbol);
    if (auto it = _operations.find(k.key); it != _operations.end()) {
        return &it->second;
    }

    return nullptr;
}

bool OperationIndex::promoteWrappers() {
    bool changed = false;
    bool again = true;

    while(again) {
        again = false;

        for (const FunctionInfo &fi : _p.getFunctions()) {
            const llvm::Function &f = *fi.f;
            if (lookup(f))
                continue;
            
            const llvm::CallBase *inner = findSinglePrimitive(f);
            if (!inner)
                continue;

            Operation x = *lookup(*inner->getCalledFunction());
            bool valid = true;
            for (std::optional<ArgRef> &r : x.roles) {
                if (r)
                    valid = valid && remapParameters(*inner, *r);
            }

            if (!valid)
                continue;

            // Identify if the call's block post-doms the entry:
            x.conditional = x.conditional ||
                !_p.getPostDomTree(_p.getFuncId(&f)).dominates(inner->getParent(), &f.getEntryBlock());


            // Fairly confident that we can do this after everything..
            llvm::StringRef s = f.getName();
            s.consume_front("\1");
            x.symbol = s;
            x.fromWrapper = true;
            _operations[x.symbol] = std::move(x);

            again = true;
            changed = true;
        }
    }

    return changed;
}

/*
 * Attempts to find a direct call whose callee is a primitive.
*/
const llvm::CallBase* OperationIndex::findSinglePrimitive(const llvm::Function &f) const {
    const llvm::CallBase *found = nullptr;

    for (const llvm::Instruction &i : llvm::instructions(f)) {
        if (auto *cb = llvm::dyn_cast<llvm::CallBase>(&i)) {
            if (const llvm::Function *c = cb->getCalledFunction(); c && lookup(*c)) {
                if (found)
                    return nullptr;
                found = cb;
            }
        }
    }

    return found;
}

/*
 * Rewrites one operand of an inner call as an operand of the wrapper.
*/
const bool OperationIndex::remapParameters(const llvm::CallBase &inner, ArgRef &r) {
    if (r.index >= inner.arg_size())
        return false;

    auto *arg = llvm::dyn_cast<llvm::Argument>(
        inner.getArgOperand(r.index)->stripPointerCasts()
    );
    if (!arg)
        return false;

    r.index = arg->getArgNo();
    return true;
}
