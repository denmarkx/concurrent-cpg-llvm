#include "program/ModuleLoader.h"

#include "llvm/ADT/SmallVector.h"
#include "llvm/IRReader/IRReader.h"
#include "llvm/Linker/Linker.h"
#include "llvm/Support/SourceMgr.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/TargetParser/Triple.h"

std::unique_ptr<llvm::Module> loadModules(llvm::StringRef paths, llvm::LLVMContext &ctx) {
    llvm::SmallVector<llvm::StringRef, 4> files;
    paths.split(files, ',', -1, false);
    std::unique_ptr<llvm::Module> dst;

    for (llvm::StringRef file : files) {
        llvm::SMDiagnostic err;
        std::unique_ptr<llvm::Module> m = llvm::parseIRFile(file, err, ctx);
        if (!m) {
            err.print("", llvm::errs());
            return nullptr;
        }

        if (!dst) {
            dst = std::move(m);
            continue;
        }

        if (m->getDataLayoutStr() != dst->getDataLayoutStr())
            return nullptr;

        llvm::Triple a(dst->getTargetTriple()), b(m->getTargetTriple());
        llvm::errs() << "load: " << file << " targets " << b.str() << ", " << files[0] << " targets " << a.str() << "\n";

        if (a.getArch() != b.getArch() || a.getOS() != b.getOS())
            return nullptr;

        m->setTargetTriple(dst->getTargetTriple());
        if (llvm::Linker::linkModules(*dst, std::move(m)))
            return nullptr;
    }

    // llvm::errs() << *dst << "\n";
    return dst;
}
