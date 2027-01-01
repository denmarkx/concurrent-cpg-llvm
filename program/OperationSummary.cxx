#include "OperationSummary.h"
#include "program/NamePattern.h"
#include "program/OperationKey.h"
#include "llvm/ADT/StringRef.h"
#include "llvm/BinaryFormat/Dwarf.h"
#include "llvm/IR/Argument.h"
#include "llvm/IR/DebugInfoMetadata.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/InstIterator.h"
#include "llvm/IR/InstrTypes.h"
#include "llvm/ADT/StringExtras.h"
#include "llvm/IR/Instruction.h"
#include "llvm/IR/Instructions.h"

#include <algorithm>
#include <optional>

OperationIndex::OperationIndex(const std::string& profiles) {
    llvm::SmallVector<llvm::StringRef, 4> dirs;
    llvm::StringRef(profiles).split(dirs, ",", -1, false);

    for (llvm::StringRef d : dirs) {
        std::filesystem::path dir(d.trim().str());
        Profile p = loadProfile(dir / "profile.yaml");
        loadOperations(dir / "operations.yaml");

        _allocators.addAll(p.allocators);
        _pures.addAll(p.pure);

        _inlines.insert(_inlines.end(), p.inlines.begin(), p.inlines.end());
        
        for (const auto &[from, to] : p.rewrites) {
            auto re = std::make_unique<llvm::Regex>(from);
            std::string err;

            if (!re->isValid(err))
                continue;
            
            _rewrites.push_back({std::move(re), to});
        }

        _profiles.push_back(std::move(p));
    }

    std::stable_sort(_patternRows.begin(), _patternRows.end(), [](const auto &a, const auto &b) {
        return a.first.specificity() > b.first.specificity();
    });

    if (_allocators.matches("hi", ""))
        llvm::errs() << "FOUND 1\n";
    if (_allocators.matches("hello", ""))
        llvm::errs() << "FOUND 2\n";
    if (_allocators.matches("test", ""))
        llvm::errs() << "FOUND 3\n";
    if (_allocators.matches("byeefjiaoewafewgm", ""))
        llvm::errs() << "FOUND 4\n";
    if (_allocators.matches("hello_there!", ""))
        llvm::errs() << "FOUND 5\n";
    if (_allocators.matches("hello_you!", ""))
        llvm::errs() << "FOUND 6\n";
    if (_allocators.matches("est", ""))
        llvm::errs() << "found 7???\n";
}

Profile OperationIndex::loadProfile(std::filesystem::path path) {
    YAML::Node data = YAML::LoadFile(path);

    std::string language = data["language"].as<std::string>();
    std::string closure = data["closure"] ? data["closure"].as<std::string>() : "";
    std::string exceptions = data["exceptions"] ? data["exceptions"].as<std::string>() : "";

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

    return p;
}

std::optional<ArgRef> OperationIndex::parseArg(const YAML::Node &v) {
    if (v.IsScalar()) {
        if (v.Scalar() == "ret")
            return ArgRef{ArgRef::kRet, std::nullopt};
        return ArgRef{v.as<uint8_t>(), std::nullopt};
    }

    if (!v.IsMap())
        return std::nullopt;

    if (v["const"]) {
        ArgRef r{ArgRef::kConst, std::nullopt};
        r.constant = v["const"].as<int64_t>();
        return r;
    }

    if (!v["arg"])
        return std::nullopt;

    ArgRef r{v["arg"].as<uint8_t>(), std::nullopt};
    if (v["deref"])
        r.deref = v["deref"].as<uint32_t>();
    if (v["closure"])
        r.closure = v["closure"].as<bool>();
    if (v["rest"])
        r.rest = v["rest"].as<bool>();
    if (v["param"])
        r.param = v["param"].as<uint8_t>();
    if (v["invoke"])
        r.invoke = r.closure = v["invoke"].as<bool>();
    return r;
}

void OperationIndex::loadOperations(std::filesystem::path path) {
    YAML::Node data = YAML::LoadFile(path);
    for (const auto &x : data) {
        if (!x["symbol"] || !x["event"]) {
            continue;
        }

        std::string symbol = x["symbol"].as<std::string>();
        std::string event = x["event"].as<std::string>();
        std::optional<Event> evt = event_from_str(event);

        if (!evt)
            continue;

        Operation summary{symbol, *evt};
        bool valid = true;

        for (auto it = x.begin(); it != x.end() && valid; it++) {
            std::string key = it->first.as<std::string>();
            if (key == "symbol" || key == "event")
                continue;

            // ..it's possible that the key here is success:
            if (key == "success") {
                summary.nonZeroSuccess = it->second.as<std::string>() == "nonzero";
                continue;
            }

            if (key == "recursive") {
                summary.recursive = it->second.as<bool>();
                continue;
            }

            std::optional<Role> role = role_from_str(key);
            std::optional<ArgRef> arg = role ? parseArg(it->second) : std::nullopt;
            if (!arg) {
                valid = false;
                break;
            }
            summary.roles[size_t(*role)] = arg;
        }

        if (!valid)
            continue;

        NamePattern pattern(symbol);
        if (pattern.invalid())
            continue;

        if (!pattern.exact()) {
            _patternRows.push_back({std::move(pattern), summary});
            continue;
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

bool OperationIndex::inSet(const NameSet &names, const llvm::Function &f) const {
    return !names.empty() && names.matches(getSymbolName(f), getSymbolKey(f).key);
}

const Operation* OperationIndex::lookup(const llvm::Function &f) const {
    auto x = match(f).row;
    if (x != nullptr) {
        // llvm::errs() << x->symbol << "\n";
    }
    return x;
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
const bool OperationIndex::remapParameters(const llvm::CallBase &inner, ArgRef &r, bool &throughMemory) {
    if (r.index >= inner.arg_size())
         return false;
 
    const llvm::Value *op = inner.getArgOperand(r.index)->stripPointerCasts();
    if (auto *arg = llvm::dyn_cast<llvm::Argument>(op)) {
        r.index = arg->getArgNo();
        return true;
    }

    auto *load = llvm::dyn_cast<llvm::LoadInst>(op);
    if (!load || r.deref || !load->getType()->isPointerTy())
         return false;
 
    const llvm::DataLayout &dl = inner.getModule()->getDataLayout();
    const llvm::Value *base = nullptr;
    int64_t off = getOffsetFrom(dl, load->getPointerOperand(), base);

    // param stored to same addr:
    const llvm::Argument *stored = nullptr;
    unsigned stores = 0;
    for (const llvm::Instruction &i : llvm::instructions(*inner.getFunction())) {
        auto *st = llvm::dyn_cast<llvm::StoreInst>(&i);
        if (!st)
            continue;

        const llvm::Value *b = nullptr;

        if (getOffsetFrom(dl, st->getPointerOperand(), b) != off || b != base)
            continue;

        stores++;
        stored = llvm::dyn_cast<llvm::Argument>(st->getValueOperand()->stripPointerCasts());
    }

    if (stores == 1 && stored) {
        r.index = stored->getArgNo();
        throughMemory = true;
        return true;
    }

    if (stores != 0)
        return false;

    if (auto *arg = llvm::dyn_cast<llvm::Argument>(base); arg && off >= 0) {
        r.index = arg->getArgNo();
        r.deref = uint32_t(off);
        throughMemory = true;
        return true;
    }
    return false;
}

bool OperationIndex::isInlineHelper(const llvm::Function &f) const {
    if (_inlines.empty())
        return false;

    llvm::StringRef key(getSymbolKey(f).key);
    key.consume_front("<");

    return llvm::any_of(_inlines, [&](const std::string &s) {
        return key.starts_with(s);
    });
}

void OperationIndex::addOperation(std::string symbol, Operation op) {
    _operations[symbol] = std::move(op);
}

Language OperationIndex::getLanguageOfSymbol(const llvm::Function &f) const {
    switch (OperationKey::getManglingType(getSymbolName(f))) {
        case OperationKey::Mangling::RUST:
            return Language::RUST;
        case OperationKey::Mangling::ITANIUM:
            return Language::CXX;
        case OperationKey::Mangling::NONE:
            break;
    }
    return Language::C;
}

const DemangledKey& OperationIndex::getSymbolKey(const llvm::Function &f) const {
    auto [it, fresh] = _keys.try_emplace(&f);
    if (fresh) {
        it->second = OperationKey::computeKey(getSymbolName(f));
        rewrite(it->second.key);
        rewrite(it->second.generic);
    }
    return it->second;
}

std::string OperationIndex::getSymbolKey(llvm::StringRef symbol) const {
    std::string key = OperationKey::computeKey(symbol).key;
    rewrite(key);
    return key;
}

bool OperationIndex::isAllocator(const llvm::Function &f) const {
    return inSet(_allocators, f)
;}

ClosureRule OperationIndex::getClosureRule(Language l) const {
    const Profile *p = getProfile(l);
    return p ? p->closure : ClosureRule::NONE;
}

bool OperationIndex::isPure(const llvm::Function &f) const {
    return f.isIntrinsic() || inSet(_allocators, f);
}

ExceptionPolicy OperationIndex::getExceptionPolicy(const llvm::Function &f) const {
    const Profile *p = getProfile(getLanguage(f));
    return p ? p->exceptions : ExceptionPolicy::UNWIND;
}

Match OperationIndex::match(const llvm::Function &f) const {
    llvm::StringRef symbol = getSymbolName(f);
    const DemangledKey &key = getSymbolKey(f);

    Match m{nullptr, key.generic};

    if (auto it = _operations.find(symbol); it != _operations.end())
        m.row = &it->second;
    else if (auto it = _operations.find(key.key); it != _operations.end())
        m.row = &it->second;
    else
        for (const auto &[pattern, op] : _patternRows) {
            if (pattern.matches(symbol) || pattern.matches(key.key)) { 
                m.row = &op;
                break;
            }
        }

    // Row's entry is a closure..those may carry the closure's type
    // as a template arg (ie: spawn<F>)..
    if (m.row && !m.row->fromWrapper && key.generic.empty()) {
        const std::optional<ArgRef> &e = (*m.row)[Role::ENTRY];
        if (e && e->closure)
            m.row = nullptr;
    }

    return m;
}

const Profile *OperationIndex::getProfile(Language l) const {
    for (const Profile &p : _profiles) {
        if (p.lang == l)
            return &p;
    }
    return nullptr;
}

void OperationIndex::forget(const llvm::Function &f) const {
    _keys.erase(&f);
    _languages.erase(&f);
}

void OperationIndex::rewrite(std::string &name) const {
    for (const auto &[re, to] : _rewrites) {
        if (name.empty())
            return;

        std::string out;
        llvm::StringRef rest = name;
        llvm::SmallVector<llvm::StringRef, 2> m;

        while (!rest.empty() && re->match(rest, &m) && !m[0].empty()) {
            size_t at = m[0].data() - rest.data();
            out += rest.substr(0, at).str() + to;
            rest = rest.drop_front(at + m[0].size());
        }
        name = out + rest.str();
    }
}

Language OperationIndex::getLanguageOfUnit(const llvm::Function &f) const {
    const llvm::DISubprogram *sp = f.getSubprogram();
    const llvm::DICompileUnit *cu = sp ? sp->getUnit() : nullptr;
    if (!cu)
        return Language::UNKNOWN;

    switch (cu->getSourceLanguage()) {
        case llvm::dwarf::DW_LANG_Rust:
            return Language::RUST;

        case llvm::dwarf::DW_LANG_C_plus_plus:
        case llvm::dwarf::DW_LANG_C_plus_plus_03:
        case llvm::dwarf::DW_LANG_C_plus_plus_11:
        case llvm::dwarf::DW_LANG_C_plus_plus_14:
        case llvm::dwarf::DW_LANG_C_plus_plus_17:
        case llvm::dwarf::DW_LANG_C_plus_plus_20:
            return Language::CXX;

        case llvm::dwarf::DW_LANG_C89:
        case llvm::dwarf::DW_LANG_C99:
        case llvm::dwarf::DW_LANG_C11:
        case llvm::dwarf::DW_LANG_C17:
        case llvm::dwarf::DW_LANG_C:
            return Language::C;

        default:
            return Language::UNKNOWN;
    }
}

Language OperationIndex::getLanguage(const llvm::Function &f) const {
    if (auto it = _languages.find(&f); it != _languages.end())
        return it->second;

    Language l = getLanguageOfUnit(f);
    if (l == Language::UNKNOWN)
        l = getLanguageOfSymbol(f);

    if (l == Language::C && !f.isDeclaration()) {
        for (const llvm::Instruction &i : llvm::instructions(f)) {
            if (auto *cb = llvm::dyn_cast<llvm::CallBase>(&i)) {
                if (const llvm::Function *g = cb->getCalledFunction())
                    if (OperationKey::getManglingType(getSymbolName(*g)) == OperationKey::Mangling::RUST) {
                        l = Language::RUST;
                        break;
                    }
            }
        }
    }

    _languages[&f] = l;
    return l;
}
