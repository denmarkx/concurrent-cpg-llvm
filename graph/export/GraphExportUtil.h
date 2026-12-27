#pragma once

#include "analysis/MemoryModel.h"
#include "analysis/MemoryModelRelations.h"
#include "analysis/ThreadResolver.h"
#include "andersen/PointsToAnalysis.h"
#include "graph/base/GraphInfo.h"
#include "graph/base/LLVMUtility.h"
#include "graph/export/GraphSink.h"
#include "program/ProgramAnalysis.h"
#include "llvm/Demangle/Demangle.h"
#include "llvm/Support/AtomicOrdering.h"
#include <string>

namespace {
    const char *eventTypeName(EventKind k) {
        static const char *names[] = {
            "read",
            "write",
            "rmw",
            "fence",
            "start",
            "exit",
            "lib",
            "init"
        };
        return names[static_cast<unsigned int>(k)];
    }

    const char *syncKindName(SyncKind k) {
        static const char *names[] = {
            "no_sync",
            "spawn",
            "atomic",
            "join",
            "lock",
            "unlock",
            "trylock",
            "rdlock",
            "cond_wait",
            "cond_signal",
            "sem_init",
            "sem_wait",
            "sem_post",
            "barrier_init",
            "barrier_wait",
            "once"
        };
        return names[static_cast<unsigned int>(k)];
    }

    const char *orderName(llvm::AtomicOrdering order) {
        return order == llvm::AtomicOrdering::NotAtomic ? "na" : llvm::toIRString(order);
    }

    const char *objectKindName(ObjectKind k) {
        switch (k) {
            case ObjectKind::GLOBAL: return "global";
            case ObjectKind::STACK: return "stack";
            case ObjectKind::HEAP: return "heap";
            case ObjectKind::FUNC: return "function";
            case ObjectKind::STATIC: return "static";
            case ObjectKind::UNIVERSAL: return "universal";
        }
        return "";
    }

    const char *mustRelName(uint8_t rel) {
        static const char *names[] = {
            "PO",
            "RF",
            "MO",
            "SW"
        };
        return rel < 4 ? names[rel] : "MEMORY";
    }

    const char *mayRelName(MayRelation r) {
        static const char *names[] = {
            "MAY_SW",
            "MAY_RF",
            "MAY_MO",
            "MUST_MO"
        };
        return names[static_cast<unsigned int>(r)];
    }

    const char *roleNames(unsigned int i) {
        static const char *roles[] = {"first", "second", "remote", "held", "takes"};
        return roles[i];
    }

    const char *languageName(Language language) {
        static const char *langs[] = {"?", "C", "C++", "Rust"};
        return langs[static_cast<unsigned int>(language)];
    }

    inline std::string instKey(uint32_t instr) {
        return "I:" + std::to_string(instr);
    }

    inline PropValue str(std::string s) {
        return s.empty() ? PropValue{} : PropValue{std::move(s)};
    }

    inline PropValue opt(uint32_t v) {
        return v == ~0u ? PropValue{} : PropValue{int64_t(v)};
    }

    inline PropValue convert(NodeProperty k, std::string_view v) {
        if (v.empty()) return {};
        if (isIntegerProperty(k)) {
            int64_t n;
            if (!llvm::StringRef(v.data(), v.size()).getAsInteger(10, n))
                return n;
        }
        if (isBooleanProperty(k))
            return v == "true";
        return std::string(v);
    }

    inline PropValue convert(EdgeProperty k, std::string_view v) {
        if (v.empty()) return {};
        if (isIntegerProperty(k)) {
            int64_t n;
            if (!llvm::StringRef(v.data(), v.size()).getAsInteger(10, n))
                return n;
        }
        return std::string(v);
    }

    inline Properties display(const std::string &name, const std::string &title="", const std::string &loc="") {
        Properties props{{"name", name}};
        if (!title.empty())
            props.push_back({"title", title});
        if (!loc.empty())
            props.push_back({"loc", loc});
        return props;
    }

    inline std::string funcName(const llvm::Function *f) {
        return DisplayName::function(f->getName());
    }

    inline std::string loc(uint32_t i, const std::vector<const llvm::Instruction*> &instrs) {
        return i < instrs.size() ? LLVMDebugUtil::location(instrs[i]) : std::string();
    }

    inline std::string threadName(uint32_t id, const ThreadResolver &tr, const ProgramAnalysis &p) {
        const Thread &t = tr.getAllThreads()[id];
        std::string entry = t.entries.empty() ? "?" : funcName(p.getFunctions()[t.entries[0]].f);
        return t.parent == ~0u ? entry : "T" + std::to_string(id) + " " + entry;
    }

    inline std::string getShortMemName(unsigned int kind) {
        static const char *memShortNames[] = {
            "R",
            "W",
            "RMW",
            "F",
            "start",
            "exit",
            "lib",
            "init"
        };
        return memShortNames[kind];
    }

};
