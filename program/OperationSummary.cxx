#include "OperationSummary.h"
#include "program/OperationKey.h"
#include "llvm/ADT/StringRef.h"
#include "llvm/IR/Argument.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/InstIterator.h"
#include "llvm/IR/InstrTypes.h"
#include "llvm/ADT/StringExtras.h"

#include <optional>
#include <yaml-cpp/yaml.h>

OperationIndex::OperationIndex(const std::string& profile) {
    std::filesystem::path path(profile);
    loadProfile(path / "profile.yaml");
    loadOperations(path / "operations.yaml");
}

void OperationIndex::loadProfile(std::filesystem::path path) {
    YAML::Node data = YAML::LoadFile(path);

    std::string language = data["language"].as<std::string>();
    std::string closure = "";
    std::string exceptions = "";

    if (data["closure"].IsDefined())
        closure = data["closure"].as<std::string>();
    if (data["exceptions"].IsDefined())
        exceptions = data["exceptions"].as<std::string>();

    Profile p;
    p.lang = getLanguageFromStr(language);
    p.closure = getClosureFromStr(closure);
    p.exceptions = getExceptionPolicyFromStr(exceptions);

    for (const YAML::Node &node : data["inlines"])
        p.inlines.push_back(node.as<std::string>());

    for (const YAML::Node &node : data["allocators"])
        p.allocators.insert(node.as<std::string>());

    for (const YAML::Node &node : data["pure"])
        p.pure.insert(node.as<std::string>());

    for (const YAML::Node &n : data["rewrites"]) {
        std::string from = n["from"].as<std::string>();
        std::string to = n["to"].as<std::string>();
        p.rewrites.push_back({from, to});
    }

    _profile = p;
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
            std::string key = it->first.as<std::string>();

            // ..it's possible that the key here is success:
            if (key == "success") {
                std::string v = it->second.as<std::string>();
                summary.nonZeroSuccess = (v == "nonzero");
                continue;
            }

            auto role = role_from_str(key);
            assert(role != std::nullopt);

            // Allow for an index or a map for args
            const YAML::Node &v = it->second;
            ArgRef argRef{v.IsMap() ? v["arg"].as<uint8_t>() : v.as<uint8_t>(), std::nullopt};
            if (v.IsMap()) {
                if (v["deref"])
                    argRef.deref = v["deref"].as<uint32_t>();
                if (v["closure"])
                    argRef.closure = v["closure"].as<bool>();
                if (v["rest"])
                    argRef.rest = v["rest"].as<bool>();
                if (v["param"])
                    argRef.closure = v["param"].as<uint8_t>();
            }

            summary.roles[size_t(*role)] = argRef;
        }
        _operations[summary.symbol] = summary;
    }
}

static llvm::StringRef getSymbolName(const llvm::Function &f) {
    llvm::StringRef symbol = f.getName();
    if (symbol.consume_front("\1")) {
        if (char prefix = f.getParent()->getDataLayout().getGlobalPrefix())
            symbol.consume_front(llvm::StringRef(&prefix, 1));
        symbol = symbol.take_until([](char c) { return c == '$'; });
    }
    return symbol;
}

const Operation* OperationIndex::lookup(const llvm::Function &f) const {
    // In-order, we'll have to check:
    //  a. exact symbol
    //  b. Itanium-demangled (TODO)
    //  c. Rust summary key (TODO)
    // im pretty sure we also have to account for __imp_ and
    // i think 32-bit targets suffix with something.

    llvm::StringRef symbol = getSymbolName(f);

    // a. exact symbol
    if (auto it = _operations.find(symbol); it != _operations.end())
        return &it->second;

    // b. language-specific demangle (TODO: only supports itanium rn)
    if (auto it = _operations.find(getSymbolKey(symbol)); it != _operations.end()) {
        return &it->second;
    }

    return nullptr;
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

bool OperationIndex::isInlineHelper(const llvm::Function &f) const {
    if (_profile->inlines.empty())
        return false;

    DemangledKey k = getSymbolKey(f);
    return llvm::any_of(_profile->inlines, [&](const std::string &s) {
        return k.key.starts_with(s);
    });
}

void OperationIndex::addOperation(std::string symbol, Operation op) {
    _operations[symbol] = std::move(op);
}

Language OperationIndex::getLanguageOfSymbol(const llvm::Function &f) const {
    llvm::StringRef symbol = getSymbolName(f);
    if (symbol.starts_with("_R"))
        return Language::RUST;

    // non-v0 rust is _ZN...17h<16 hex>E.
    if (symbol.starts_with("_ZN") && symbol.ends_with("E") && symbol.size() > 22) {
        // but since that's kinda like itanium, we check for the hex
        llvm::StringRef h = symbol.drop_back(1).take_back(19);
        if (h.starts_with("17h") && llvm::all_of(h.drop_front(3), [](char c) { return llvm::isHexDigit(c);}))
            return Language::RUST;
    }

    if (symbol.starts_with("_Z"))
        return Language::CXX;
    return Language::C;
}

DemangledKey OperationIndex::getSymbolKey(const llvm::Function &f) const {
    DemangledKey key = OperationKey::computeKey(getSymbolName(f));
    OperationKey::rewrite(_profile->rewrites, key.key);
    OperationKey::rewrite(_profile->rewrites, key.generic);
    return key;
}

std::string OperationIndex::getSymbolKey(llvm::StringRef symbol) const {
    DemangledKey key = OperationKey::computeKey(symbol);
    OperationKey::rewrite(_profile->rewrites, key.key);
    return key.key;
}

bool OperationIndex::isAllocator(const llvm::Function &f) const {
    if (_profile->allocators.empty())
        return false;

    if (_profile->allocators.contains(getSymbolName(f).str()))
        return true;

    DemangledKey k = getSymbolKey(f);
    return _profile->allocators.contains(k.key);
}

ClosureRule OperationIndex::getClosureRule(Language l) const {
    return _profile->closure;
}

bool OperationIndex::isPure(const llvm::Function &f) const {
    return f.isIntrinsic() || _profile->pure.contains(getSymbolName(f).str()) ||
        _profile->pure.contains(getSymbolKey(f).key);
}

ExceptionPolicy OperationIndex::getExceptionPolicy() const {
    return _profile->exceptions;
}
