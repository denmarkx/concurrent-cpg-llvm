#include "GraphExport.h"
#include "analysis/LockOrder.h"
#include "analysis/Lockset.h"
#include "analysis/MemoryModel.h"
#include "analysis/SyncModel.h"
#include "analysis/ThreadResolver.h"
#include "andersen/PointsToAnalysis.h"
#include "graph/base/GraphInfo.h"
#include "graph/base/GraphNode.h"
#include "graph/base/NodeManager.h"
#include "parsing/GraphParserPass.h"
#include "program/OperationSummary.h"
#include "program/ProgramAnalysis.h"
#include "util/Debug.h"
#include "llvm/ADT/BitVector.h"
#include "llvm/IR/Instruction.h"
#include <algorithm>
#include <string>

void GraphExport::exportGraph() {
    const ProgramAnalysis &p = _analysis.program();
    const PointsToAnalysis &pta = _analysis.pointsTo();
    const OperationIndex &ops = _analysis.operations();
    const ThreadResolver &tr = _analysis.threads();
    const MemoryModel &mm = _analysis.memory();
    const Lockset &locks = _analysis.locks();
    const LockOrder &order = _analysis.lockOrder();
    const std::vector<SyncEvent> &events = _analysis.syncEvents();

    const auto &instrs = p.getInstructions();
    unsigned int nf = p.getFunctions().size();

    llvm::BitVector keep(p.getFunctions().size(), true);
    std::vector<uint32_t> work;

    auto want = [&](uint32_t f) {
        if (f < nf && !keep.test(f)) {
            keep.set(f);
            work.push_back(f);
        }
    };

    auto wantInstr = [&](uint32_t i) {
        if (i < instrs.size())
            want(p.getFunctionByInstrId(i));
    };

    for (const Thread &t : tr.getAllThreads())
        for (uint32_t f : t.entries)
            want(f);

    for (const SyncEvent &e : events)
        wantInstr(e.instr);

    for (const MemoryEvent &e : mm.getEvents())
        if (e.instr != ~0u)
            wantInstr(e.instr);

    for (const Access &a : locks.getAccesses().all())
        wantInstr(a.instr);

    for (const LockEdge &e : order.edges()) {
        wantInstr(e.at);
        wantInstr(e.via);
    }

    while (!work.empty()) {
        const FunctionInfo &fi = p.getFunctions()[work.back()];
        work.pop_back();
        if (fi.f->isDeclaration())
            continue;

        for (uint32_t i=fi.startInstr; i <= fi.endInstr && i < instrs.size(); i++)
            if (auto it=pta.callTgts.find(i); it != pta.callTgts.end())
                for (const llvm::Function *c : it->second)
                    want(p.getFuncId(c));
    }

    WARN("keep cnt = {}", keep.count());

    GraphParserPass parser(_nodeMgr, [&](const llvm::Function &f) {
        uint32_t k = p.getFuncId(&f);
        return k != ~0u && keep.test(k);
    }, true);
    parser.runOnModule(const_cast<llvm::Module&>(*p.m));

    for (const PtsObj &o : pta.objs) {
        if (o.site && llvm::isa<llvm::GlobalValue>(o.site))
            _nodeMgr.getOrCreateNode(o.site);
    }

    for (const Thread &t : tr.getAllThreads()) {
        for (uint32_t f : t.entries) {
            _nodeMgr.getOrCreateNode(p.getFunctions()[f].f);
        }
    }

    for (const SpawnInfo &s : pta.spawns) {
        for (const llvm::Function *f : s.routines)
            _nodeMgr.getOrCreateNode(f);
    }

    createComponents();
    _sink.end();
}

void GraphExport::createComponents() {
    GraphData data{"", {}, _sink};

    const std::vector<const GraphNode*> &all = _nodeMgr.getAllNodes();
    unsigned int maxID = 0;

    for (const GraphNode *n : all)
        maxID = std::max(maxID, n->getID());

    std::vector<Name> names(maxID+1);
    for (const GraphNode *n : all)
        names[n->getID()] = getName(*n);

    /*
     *
     * Nodes
     *
    */
    for (const GraphNode *n : all) {
        const Name &name = names[n->getID()];

        std::string labels = name.label;
        for (std::string_view l : n->getLabels()) {
            if (l != name.label)
                labels += ":" + std::string(l);
        }

        Properties props;
        if (!n->getName().empty())
            props.push_back({"name", n->getName()});

        data.node(labels, name.key, props);
    }

    /*
     *
     * Edges
     *
    */
    for (const GraphNode *n : all) {
        const Name &from = names[n->getID()];

        uint32_t fromInstr = ~0u;
        if (auto *instr = llvm::dyn_cast_or_null<llvm::Instruction>(n->getValue()); 
            instr && from.label == "Instruction") {
            fromInstr = _analysis.program().getInstrId(instr);
        }

        for (const GraphEdge &e : n->getEdges()) {
            if (e.end > maxID)
                continue; // missing????

            const Name &to = names[e.end];
            
            Properties props;

            data.edge(edge_type_string(e.type), from.label, from.key, to.label, to.key, props);
        }
    }
}

const Name GraphExport::getName(const GraphNode &n) const {
    const llvm::Value *v = n.getValue();
    std::string id = std::to_string(n.getID());

    const ProgramAnalysis &p = _analysis.program();

    if (n.getNodeType() == SWITCH_CASE || !v)
        return {"Case", "N:" + id};
    if (auto *instr = llvm::dyn_cast<llvm::Instruction>(v)) {
        uint32_t k = p.getInstrId(instr);
        return {"Instruction", k != ~0u ? "I:" + std::to_string(k) : "N:" + id};
    }
    if (auto *func = llvm::dyn_cast<llvm::Function>(v)) {
        uint32_t k = p.getFuncId(func);
        return {"Function", k != ~0u ? "F:" + std::to_string(k) : "F:d" + id};
    }
    if (auto *bb = llvm::dyn_cast<BasicBlock>(v)) {
        return {"BasicBlock", "B:" + std::to_string(p.getBlock(bb))};
    }

    if (llvm::isa<Argument>(v)) return {"Parameter", "N" + id};
    if (llvm::isa<GlobalValue>(v)) return {"Gllobal", "N" + id};

    return {"Value", "N:" + id};
}
