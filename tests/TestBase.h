#pragma once

#include "llvm/ADT/SparseBitVector.h"
#include "llvm/ADT/StringRef.h"
#include "llvm/IR/Instruction.h"
#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/Module.h"
#include "llvm/IRReader/IRReader.h"
#include "llvm/Support/SourceMgr.h"
#include "llvm/IR/InstIterator.h"
#include "andersen/PointsToAnalysis.h"
#include "program/OperationSummary.h"
#include "program/ProgramAnalysis.h"
#include "program/AtomicNormalization.h"

#include <cassert>
#include <format>
#include <memory>
#include <set>
#include <string>

template <typename... Args>
void _assert(const char* expr, std::format_string<Args...> fmt, Args&&... args) {
    auto msg = std::format(fmt, std::forward<Args>(args)...);

    std::fprintf(stderr, "\x1b[38;2;255;138;138mAssertion: (%s), %s\x1b[0m\n\n",
        expr, msg.c_str());
    std::abort();
}

#define assertf(expr, fmt, ...) \
    (static_cast<bool>(expr) \
        ? void(0) \
        : _assert(#expr, fmt __VA_OPT__(,) __VA_ARGS__))

static std::unique_ptr<llvm::LLVMContext> _ctx;
static std::unique_ptr<llvm::Module> _m;
static std::unique_ptr<ProgramAnalysis> _p;

inline const ProgramAnalysis& loadFile(const std::string &file, const OperationIndex &index) {
    llvm::SMDiagnostic error;

    _ctx = std::make_unique<llvm::LLVMContext>();
    _m = llvm::parseIRFile(file, error, *_ctx);
    if (!_m) {
        error.print("", llvm::errs());
    }

    inlineAtomicHelpers(*_m, index);

    _p = std::make_unique<ProgramAnalysis>();
    _p->index(*_m);
    return *_p;
}

inline const llvm::Function* func(llvm::StringRef name) {
    return _p->m->getFunction(name);
}

inline uint32_t funcID(llvm::StringRef name) {
    return _p->getFuncId(_p->m->getFunction(name));
}

inline const llvm::Value *value(llvm::StringRef fName, llvm::StringRef name) {
    const llvm::Function *f = func(fName);
    for (const llvm::Argument &a : f->args())
        if (a.getName() == name)
            return &a;
    for (const llvm::Instruction &instr : llvm::instructions(*f))
        if (instr.getName() == name)
            return &instr;
    return nullptr;
}

inline uint32_t instID(llvm::StringRef fName, llvm::StringRef name) {
    const auto *instr = llvm::dyn_cast<llvm::Instruction>(value(fName, name));
    return _p->getInstrId(instr);
}

inline std::set<std::string> sites(const PointsToAnalysis &pta, const llvm::SparseBitVector<> &s) {
    std::set<std::string> out;
    for (uint32_t loc : s) {
        const PtsObj &obj = pta.objs[pta.locs[loc].objectId];
        std::string n = obj.site ? obj.site->getName().str() : "";
        if (pta.locs[loc].offset) {
            n += "+" + std::to_string(pta.locs[loc].offset);
        }
        out.insert(n);
    }
    return out;
}

inline uint32_t storeTo(llvm::StringRef f, llvm::StringRef g, unsigned int k=0) {
    for (const llvm::Instruction &instr : llvm::instructions(func(f))) {
        if (auto *store = llvm::dyn_cast<llvm::StoreInst>(&instr)) {
            if (store->getPointerOperand()->getName() == g && k-- == 0)
                return _p->getInstrId(&instr);
        }
    }
    assert(false && "No store found.");
    return ~0u;
}
