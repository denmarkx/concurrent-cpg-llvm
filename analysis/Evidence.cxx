#include "analysis/AnalysisRun.h"
#include "andersen/HeapTypes.h"
#include "andersen/PointsToAnalysis.h"
#include "llvm/Analysis/AliasAnalysis.h"
#include "llvm/Analysis/MemoryLocation.h"
#include "llvm/Analysis/TargetLibraryInfo.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/GlobalValue.h"
#include "llvm/IR/Instruction.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/Metadata.h"
#include "llvm/Support/Casting.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/TargetParser/Triple.h"
#include "llvm/Transforms/Utils/Cloning.h"
#include "llvm/Analysis/TypeBasedAliasAnalysis.h"
#include <fstream>
#include <ios>

typedef std::vector<std::pair<const WitnessAccess*, const WitnessAccess*>> WitnessPairType;

bool noAlias(llvm::AAResults &aa, const llvm::Instruction *a, const llvm::Instruction *b) {
    auto locA = llvm::MemoryLocation::getOrNone(a);
    auto locB = llvm::MemoryLocation::getOrNone(b);
    return locA && locB && aa.alias(*locA, *locB) == llvm::AliasResult::NoAlias;
}

std::string at(const llvm::Instruction *instr) {
    if (!instr)
        return "";

    std::string loc = llvm::Function::dropLLVMManglingEscape(instr->getFunction()->getName()).str();
    if (size_t c = loc.find(".clone"); c != std::string::npos)
        loc = loc.substr(0, c);
    if (auto &d = instr->getDebugLoc())
        loc += ":" + std::to_string(d.getLine());
    return loc;
}

std::string getObjectName(const PtsObj &o) {
    if (auto *instr = llvm::dyn_cast<llvm::Instruction>(o.site)) {
        std::string n = at(instr);
        if (auto *c = llvm::dyn_cast<llvm::CallBase>(instr)) {
            if (auto *f = c->getCalledFunction()) {
                n = f->getName().str() + " at " + n;
            }
            if (llvm::isa<llvm::AllocaInst>(instr))
                n = "local at " + n;
            return n;
        }
    }
    return o.site->getName().str();
}

std::string getLocName(PointsToAnalysis &pta, uint32_t l) {
    const PtsObj &o = pta.objs[pta.locs[l].objectId];
    return getObjectName(o) + " +" + std::to_string(pta.locs[l].offset);
}

const std::string& AnalysisRun::getCauseOf(HeapTypes &heap, uint32_t l) {
    auto it = _causes.find(l);
    if (it == _causes.end())
        it = _causes.emplace(l, getDegradeCause(heap, l)).first;
    return it->second;
}

std::string AnalysisRun::getDegradeCause(HeapTypes &heap, uint32_t l) {
    uint32_t o = _pta->locs[l].objectId;
    const PtsObj &obj = _pta->objs[o];

    if (obj.kind == ObjectKind::UNIVERSAL)
        return "collapsed into universal object.";

    if (auto *c = llvm::dyn_cast_or_null<llvm::CallBase>(obj.site)) {
        if (auto *f = c->getCalledFunction(); f && f->isDeclaration() && !_index->isAllocator(*f))
            return "memory returned by " + f->getName().str() + " is not tracked by library model.";
    }

    if (!_conflicting.count(l))
        return "";

    std::string cause = "memory of several types on one location of " + getObjectName(obj);
    llvm::Type *layout = nullptr;

    if (auto *g = llvm::dyn_cast_or_null<llvm::GlobalVariable>(obj.site))
        layout = g->getValueType();
    else if (auto *a = llvm::dyn_cast_or_null<llvm::AllocaInst>(obj.site))
        layout = a->getAllocatedType();
    else if (llvm::isa_and_nonnull<llvm::CallBase>(obj.site)) {
        if (const HeapLayout *hl = heap.layoutOf(obj.site)) {
            layout = hl->type;
        }
    }

    if (auto *arr = llvm::dyn_cast_or_null<llvm::ArrayType>(layout); arr && obj.stride)
        layout = arr->getElementType();

    bool elements = layout && obj.stride && _p->m->getDataLayout().getTypeAllocSize(layout) == obj.stride;
    if (elements) {
        cause += " (one location for all its elements)";
    } else if (llvm::isa_and_nonnull<llvm::CallBase>(obj.site) && !heap.layoutOf(obj.site)) {
        cause += ": one allocation used as several types";
    }
    return cause;
}

void AnalysisRun::classify(Finding &f) {
    if (f.accesses.size() < 2)
        return;

    HeapTypes heap(_p->m->getDataLayout());
    llvm::TargetLibraryInfoImpl tlii(llvm::Triple(_p->m->getTargetTriple()));
    llvm::TargetLibraryInfo tli(tlii);
    llvm::AAResults aa(tli);
    llvm::TypeBasedAAResult tbaa(false);
    aa.addAAResult(tbaa);

    // identify locations whose accesses carry tags that cant alias
    std::map<uint32_t, std::map<const llvm::MDNode*, const llvm::Instruction*>> tagsAt;
    for (const Access &acc : _ls->getAccesses().all()) {
        const llvm::Instruction *instr = _p->getInstructions()[acc.instr];
        const llvm::MDNode *t = instr->getMetadata(llvm::LLVMContext::MD_tbaa);
        
        if (!t || !llvm::MemoryLocation::getOrNone(instr))
            continue;

        for (uint32_t l : acc.locations)
            tagsAt[l].try_emplace(t, instr);
    }

    // now we can populate conflicting
    for (auto &[l, tags] : tagsAt) {
        if (tags.size() < 2)
            continue;

        std::vector<const llvm::Instruction*> reps;
        for (auto &[t, i] : tags) {
            reps.push_back(i);
        }

        bool found = false;
        for (size_t x=0; x < reps.size() && !found; x++) {
            for (size_t y=x+1; y < reps.size() && !found; y++) {
                found = noAlias(aa, reps[x], reps[y]);
            }
        }

        if (found)
            _conflicting.insert(l);
    }

    WitnessPairType pairs;
    if (f.type == FindingType::RACE) {
        pairs.push_back({&f.accesses[0], &f.accesses[1]});
    } else {
        const WitnessAccess *remote = nullptr;
        for (const WitnessAccess &a : f.accesses) {
            if (a.role == AccessRole::REMOTE)
                remote = &a;
        }

        if (!remote)
            return;

        for (const WitnessAccess &a : f.accesses) {
            if (&a != remote)
                pairs.push_back({&a, remote});
        }
    }

    // refuted is best proven by noalias
    bool refuted = true;
    for (auto &[a, b] : pairs) {
        refuted = refuted && noAlias(
            aa,
            _p->getInstructions()[a->instr],
            _p->getInstructions()[b->instr]
        );
    }

    if (refuted) {
        f.triage = Triage::REFUTED;
        return;
    }

    // next would be the locs they meet on:
    std::vector<uint32_t> shared;
    for (auto &[a, b] : pairs) {
        for (uint32_t l : a->locations)
            if (llvm::is_contained(b->locations, l) && !llvm::is_contained(shared, l))
                shared.push_back(l);
    }

    std::sort(shared.begin(), shared.end());
    for (uint32_t l : shared) {
        if (getCauseOf(heap, l).empty()) {
            f.triage = Triage::REPORTED;
            f.locKey = getLocName(*_pta, l);
            f.locId = l;
            return;
        }
    }

    if (shared.empty()) {
        f.locKey = "?";
        return;
    }

    // otherwise, we'll say approx
    f.triage = Triage::DEGRADED;

    uint32_t front = shared.front();
    f.cause = getCauseOf(heap, shared.front());
}

void AnalysisRun::classifyEvidence() {
    if (_races.empty() && _atomicity.empty())
        return;

    std::ofstream triage("triage.csv", std::ios_base::binary);
    triage << "TRIAGE_TYPE,CAUSE,LOC_KEY,LOC_ID\n";

    auto write = [&](const Finding &f) {
        triage << toString(f.triage) << ","
            << f.cause << ","
            << f.locKey << ","
            << f.locId << "\n";
    };

    for (Finding &f : _races) {
        classify(f);
        write(f);
    }

    for (Finding &f : _atomicity) {
        classify(f);
        write(f);
    }

    triage.flush();
    triage.close();
}