#include "GraphParserPass.h"

bool GraphParserPass::runOnModule(llvm::Module &module) {
    return false;
}

char GraphParserPass::ID = 0;
static llvm::RegisterPass<GraphParserPass> X("parse", "GraphParserPass", true, true);
