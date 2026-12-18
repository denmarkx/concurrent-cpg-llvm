#pragma once

#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/Module.h"
#include "llvm/IRReader/IRReader.h"
#include "llvm/Support/SourceMgr.h"
#include "llvm/IR/InstIterator.h"
#include "program/ProgramAnalysis.h"

#include <cassert>
#include <memory>

static std::unique_ptr<llvm::LLVMContext> _ctx;
static std::unique_ptr<llvm::Module> _m;
static std::unique_ptr<ProgramAnalysis> _p;

inline const ProgramAnalysis& loadFile(const std::string &file) {
    llvm::SMDiagnostic error;

    _ctx = std::make_unique<llvm::LLVMContext>();
    _m = llvm::parseIRFile(file, error, *_ctx);
    if (!_m) {
        error.print("", llvm::errs());
    }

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
