#include "program/OperationKey.h"
#include "program/OperationSummary.h"
#include "llvm/IR/Attributes.h"
#include "llvm/IR/BasicBlock.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/PassManager.h"
#include "llvm/Passes/PassBuilder.h"
#include "llvm/Support/Error.h"

unsigned int inlineAtomicHelpers(llvm::Module &m, const OperationIndex &s) {
    unsigned int n = 0;
    for (llvm::Function &f : m) {
        if (f.isDeclaration() || !s.isInlineHelper(f))
            continue;
        f.removeFnAttr(llvm::Attribute::NoInline);
        f.removeFnAttr(llvm::Attribute::OptimizeNone);
        f.addFnAttr(llvm::Attribute::AlwaysInline);
        n++;
    }

    unsigned int constSwitches = 0;
    for (llvm::Function &f : m)
        for (llvm::BasicBlock &bb : f)
            if (auto *sw = llvm::dyn_cast<llvm::SwitchInst>(bb.getTerminator()))
                constSwitches += llvm::isa<llvm::ConstantInt>(sw->getCondition());
    if (n == 0 && constSwitches == 0)
        return 0;

    llvm::LoopAnalysisManager lam;
    llvm::FunctionAnalysisManager fam;
    llvm::CGSCCAnalysisManager cgscc;
    llvm::ModuleAnalysisManager mam;
    llvm::PassBuilder pb;

    pb.registerModuleAnalyses(mam);
    pb.registerCGSCCAnalyses(cgscc);
    pb.registerFunctionAnalyses(fam);
    pb.registerLoopAnalyses(lam);
    pb.crossRegisterProxies(lam, fam, cgscc, mam);

    llvm::ModulePassManager mpm;
    if (llvm::Error e = pb.parsePassPipeline(mpm, "always-inline,function(sroa,sccp,simplifycfg,loop-simplify)"))
        llvm::report_fatal_error(std::move(e));
    mpm.run(m, mam);
    return n;
}
