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
#include "llvm/ADT/SparseBitVector.h"
#include "llvm/IR/Instruction.h"
#include "graph/export/GraphExportUtil.h"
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
    createMemoryLayer();
    createThreadSyncLayer();
    _sink.end();
}

void GraphExport::createComponents() {
    const std::vector<const GraphNode*> &all = _nodeMgr.getAllNodes();
    unsigned int maxID = 0;

    for (const GraphNode *n : all)
        maxID = std::max(maxID, n->getID());

    _names.reserve(maxID+1);
    for (const GraphNode *n : all)
        _names[n->getID()] = getName(*n);

    /*
     *
     * Nodes
     *
    */
    for (const GraphNode *n : all) {
        const Name &name = _names[n->getID()];

        std::string labels = name.label;
        for (std::string_view l : n->getLabels()) {
            if (l != name.label)
                labels += ":" + std::string(l);
        }

        Properties props;
        if (!n->getName().empty())
            props.push_back({"name", n->getName()});

        _data.node(labels, name.key, props);
    }

    /*
     *
     * Edges
     *
    */
    for (const GraphNode *n : all) {
        const Name &from = _names[n->getID()];

        uint32_t fromInstr = ~0u;
        if (auto *instr = llvm::dyn_cast_or_null<llvm::Instruction>(n->getValue()); 
            instr && from.label == "Instruction") {
            fromInstr = _analysis.program().getInstrId(instr);
        }

        for (const GraphEdge &e : n->getEdges()) {
            if (e.end > maxID)
                continue; // missing????

            const Name &to = _names[e.end];
            
            Properties props;

            _data.edge(edge_type_string(e.type), from.label, from.key, to.label, to.key, props);
        }
    }
}

void GraphExport::createMemoryLayer() {
    const ProgramAnalysis &p = _analysis.program();
    const PointsToAnalysis &pta = _analysis.pointsTo();
    const Lockset &locks = _analysis.locks();
    const auto instrs = p.getInstructions();

    auto siteInstr = [&](uint32_t o) -> uint32_t {
        auto *instr = llvm::dyn_cast_or_null<llvm::Instruction>(pta.objs[o].site);
        return instr ? p.getInstrId(instr) : ~0u;
    };

    for (uint32_t o = 0; o < pta.objs.size(); o++) {
        const PtsObj &po = pta.objs[o];
        std::string key = "O:" + std::to_string(o);
        _data.node("MemoryObject", key, {
            {"kind", "todo"},
            {"site", "todo"},
            {"singleton", po.singleton},
            {"collapsed", po.collapsed},
        });

        if (uint32_t i=siteInstr(o); i != ~0u) {
            if (i < instrs.size() && _nodeMgr.find(instrs[i]))
                _data.edge("ALLOCATED_AT", "MemoryObject", key, "Instruction", "I:" + std::to_string(i));
        } else if (po.site && llvm::isa<llvm::GlobalValue>(po.site)) {
            // TODO
        }
    }

    for (uint32_t l=0; l < pta.locs.size(); l++) {
        _data.node("Location", "L:" + std::to_string(l), {{"offset", int64_t(pta.locs[l].offset)}});
        _data.edge("FIELD_OF", "Location", "L:" + std::to_string(l), "MemObject", "O:" + std::to_string(pta.locs[l].objectId));
    }

    for (const Access &a : locks.getAccesses().all()) {
        for (uint32_t l : a.locations) {
            Properties props{{"atomic", a.atomic}, {"size", int64_t(a.size)}};
            if (a.isRead)
                _data.edge("READS", "Location", "I:" + std::to_string(a.instr), "Location", "L:" + std::to_string(l), props);
            if (a.isWrite)
                _data.edge("WRITES", "Location", "I:" + std::to_string(a.instr), "Location", "L:" + std::to_string(l), props);
        }

        // locks held on every path to access (must), lock held on some paths only is the shape of a lock on
        // one side of a language boundary takes an the other does not.
        const llvm::SparseBitVector<> &must = locks.getMustAt(a.instr);
        llvm::SparseBitVector<> held = locks.getMayAt(a.instr);
        held |= must;

        llvm::DenseSet<uint32_t> seen;
        for (uint32_t h : held) {
            uint32_t l = h & ~sharedBit;
            if (!seen.insert(l).second)
                continue;

            bool exclusive = held.test(l);
            _data.edge("HOLDS", "Instruction", "I:" + std::to_string(a.instr),
                "Location", "L:" + std::to_string(l), {
                    {"mode", std::string(exclusive ? "exclusive" : "shared")},
                    {"must", must.test(l) || must.test(l | sharedBit)}
                }
            );
        }
    }
}

void GraphExport::createThreadSyncLayer() {
    const ProgramAnalysis &p = _analysis.program();
    const ThreadResolver &tr = _analysis.threads();
    const std::vector<SyncEvent> &events = _analysis.syncEvents();
    const PointsToAnalysis &pta = _analysis.pointsTo();
    const auto instrs = p.getInstructions();

    auto getArgOf = [&](const SyncEvent &e, Role r) -> const llvm::Value* {
        auto *cb = llvm::dyn_cast<llvm::CallBase>(instrs[e.instr]);
        if (!cb || !e.op || !(*e.op)[r]) return nullptr;

        const ArgRef &a = *(*e.op)[r];
        return a.index < cb->arg_size() ? cb->getArgOperand(a.index) : nullptr;
    };

    for (const Thread &t : tr.getAllThreads()) {
        std::string key = "T:" + std::to_string(t.id);
        uint32_t entry = t.entries.empty() ? ~0u : t.entries[0];

        _data.node("Thread", key, {
            {"entry", "todo"},
            {"mu", std::string(t.m == Count::W ? "w" : "1")},
            {"fullJoin", t.fullJoin},
            {"groupJoined", t.aggregateJoined},
            {"recursive", t.recursive},
        });
    }

    for (uint32_t k=0; k < events.size(); k++) {
        const SyncEvent &e = events[k];
        std::string key = "S:" + std::to_string(k);

        _data.node("SyncEvent", key, {
            {"kind", "TODO"},
            {"step", int64_t(e.step)},
            {"strong", e.strong},
            {"singleCallee", e.hasSingleCallee},
        });
        toInstr("AT", "SyncEvent", key, e.instr);

        for (uint32_t l : e.locations) {
            _data.edge("ON", "SyncEvent", key, "Location", "L" + std::to_string(l), {
                {"lock", l == e.lockLocation}
            });
        }

        // Sync Event handler:
        if (e.kind == SyncKind::JOIN)
            for (const Thread &t : tr.getAllThreads())
                if (mayJoin(e, t))
                    _data.edge("JOINS", "SyncEvent", key, "Thread", "T:" + std::to_string(t.id));

        if (e.kind == SyncKind::SPAWN) {
            for (const SpawnInfo &s : pta.spawns) {
                if (s.site == e.instr)
                    for (const llvm::Function *f : s.routines)
                        _data.edge("THREAD_ROUTINE", "SyncEvent", key, "Function", getNodeNameOf(f)->key);
            }
            toValue("THREAD_DATA", "SyncEvent", key, getArgOf(e, Role::DATA));
            toValue("THREAD_HANDLE", "SyncEvent", key, getArgOf(e, Role::DATA));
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

void GraphExport::toValue(llvm::StringRef type, llvm::StringRef fromLabel, const std::string &from, 
    const llvm::Value *v, Properties props) {

    if (const Name *n = getNodeNameOf(v))
        _data.edge(type, fromLabel, from, n->label, n->key);
}

void GraphExport::toInstr(llvm::StringRef type, llvm::StringRef fromLabel, const std::string &from,
    uint32_t instr, Properties props) {
    if (!hasInstr(instr))
        return;
    _data.edge(type, fromLabel, from, "Instruction", instKey(instr), std::move(props));
}

const Name* GraphExport::getNodeNameOf(const llvm::Value *v) {
    const GraphNode *n = v ? _nodeMgr.find(v) : nullptr;
    return n ? &_names[n->getID()] : nullptr;
}

bool GraphExport::hasInstr(uint32_t instr) const {
    auto instrs = _analysis.program().getInstructions();
    return instr < instrs.size() && _nodeMgr.find(instrs[instr]);
}
