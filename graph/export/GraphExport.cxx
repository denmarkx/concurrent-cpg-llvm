#include "GraphExport.h"
#include "analysis/AnalysisRun.h"
#include "analysis/LockOrder.h"
#include "analysis/Lockset.h"
#include "analysis/MemoryModel.h"
#include "analysis/MemoryModelRelations.h"
#include "analysis/SyncModel.h"
#include "analysis/ThreadResolver.h"
#include "andersen/PointsToAnalysis.h"
#include "graph/base/GraphInfo.h"
#include "graph/base/GraphNode.h"
#include "graph/base/NodeManager.h"
#include "graph/nodes/AllocaNode.h"
#include "parsing/GraphParserPass.h"
#include "program/OperationSummary.h"
#include "program/ProgramAnalysis.h"
#include "util/Debug.h"
#include "llvm/ADT/BitVector.h"
#include "llvm/ADT/SparseBitVector.h"
#include "llvm/IR/Instruction.h"
#include "llvm/IR/Instructions.h"
#include "llvm/Support/AtomicOrdering.h"
#include "graph/export/GraphExportUtil.h"
#include <algorithm>
#include <set>
#include <string>
#include <variant>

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

    llvm::BitVector keep(p.getFunctions().size(), false);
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

    for (const auto v : {_analysis.races(), _analysis.atomicity(), _analysis.deadlocks()})
        for (const Finding &f : v)
            for (const WitnessAccess &w : f.accesses)
                wantInstr(w.instr);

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

    for (const auto &[i, tgts] : pta.callTgts) {
        if (hasInstr(i))
            for (const llvm::Function *f : tgts)
                _nodeMgr.getOrCreateNode(f);
    }

    GraphParserPass::finishNames(_nodeMgr);

    _sink.begin();
    createComponents();
    createFFICrossings();
    createMemoryLayer();
    createThreadSyncLayer();
    createRC11();
    createRAFindings();
    createDLFindings();
    _sink.end();
}

void GraphExport::createComponents() {
    const PointsToAnalysis &pta = _analysis.pointsTo();
    const std::vector<const GraphNode*> &all = _nodeMgr.getAllNodes();
    unsigned int maxID = 0;

    for (const GraphNode *n : all)
        maxID = std::max(maxID, n->getID());

    _names.resize(maxID+1);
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

        std::vector<std::pair<std::string, PropValue>> own;
        for (const auto &[k, v] : n->getProperties()) {
            if (PropValue c = convert(k, toStringView(v)); !std::holds_alternative<std::monostate>(c))
                own.push_back({std::string(node_property_string(k)), std::move(c)});
        }
        std::sort(own.begin(), own.end(), [](const auto &a, const auto &b) {
            return a.first < b.first;
        });
        props.insert(props.end(), own.begin(), own.end());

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
            for (const auto &[k, v] : e.properties) {
                if (PropValue c = convert(k, toStringView(v)); !std::holds_alternative<std::monostate>(c))
                    props.push_back({std::string(edge_property_string(k)), std::move(c)});
            }

            _data.edge(edge_type_string(e.type), from.label, from.key, to.label, to.key, props);
        }
    }

    // cpg handles calls, but we can handle direct ones here i suppose
    const ProgramAnalysis &p = _analysis.program();
    const auto &instrs = p.getInstructions();

    for (const auto &[i, tgts] : pta.callTgts) {
        if (!hasInstr(i))
            continue;

        auto *cb = llvm::dyn_cast<llvm::CallBase>(instrs[i]);
        const llvm::Value *direct = cb ?
            cb->getCalledOperand()->stripPointerCastsAndAliases() :
            nullptr;
        for (const llvm::Function *f : tgts) {
            if (f == direct)
                continue;

            if (const Name *to = getNodeNameOf(f))
                _data.edge("CALLS", "Instruction", instKey(i), to->label, to->key, {{"indirect", true}});
        }
    }

    // and last thing to do here is gep indices..
    for (const GraphNode *n : all) {
        auto *gep = llvm::dyn_cast_or_null<llvm::GetElementPtrInst>(n->getValue());
        if (!gep || _names[n->getID()].label != "Instruction")
            continue;

        for (unsigned int k=1; k < gep->getNumOperands(); k++) {
            if (!llvm::isa<llvm::Constant>(gep->getOperand(k)))
                if (const Name *v = getNodeNameOf(gep->getOperand(k)))
                    _data.edge("INDEX", "Instruction", _names[n->getID()].key,
                        v->label, v->key, {{"position", int64_t(k-1)}});
        }
    }
}

void GraphExport::createFFICrossings() {
    const std::vector<const GraphNode*> &all = _nodeMgr.getAllNodes();
    const PointsToAnalysis &pta = _analysis.pointsTo();
    const ProgramAnalysis &p = _analysis.program();
    const ThreadResolver &tr = _analysis.threads();
    const auto &instrs = p.getInstructions();

    for (const GraphNode *n : all) {
        auto *cb = llvm::dyn_cast_or_null<llvm::CallBase>(n->getValue());
        if (!cb || _names[n->getID()].label != "Instruction")
            continue;

        uint32_t i = p.getInstrId(cb);
        auto *direct = llvm::dyn_cast<llvm::Function>(
            cb->getCalledOperand()->stripPointerCastsAndAliases()
        );

        if (direct)
            addCrossing("FFI_CALL", i, *cb->getFunction(), *direct, {{"indirect", false}});

        if (auto it = pta.callTgts.find(i); it != pta.callTgts.end()) {
            for (const llvm::Function *f : it->second)
                if (f != direct)
                    addCrossing("FFI_CALL", i, *cb->getFunction(), *f, {{"indirect", true}});
        }
    }

    for (const Thread &t : tr.getAllThreads()) {
        if (t.site != ~0u && hasInstr(t.site))
            for (uint32_t e : t.entries)
                addCrossing("FFI_SPAWN", t.site, *instrs[t.site]->getFunction(), *p.getFunctions()[e].f);
    }
}

void GraphExport::createMemoryLayer() {
    const ProgramAnalysis &p = _analysis.program();
    const PointsToAnalysis &pta = _analysis.pointsTo();
    const Lockset &locks = _analysis.locks();
    const auto &instrs = p.getInstructions();

    auto siteInstr = [&](uint32_t o) -> uint32_t {
        auto *instr = llvm::dyn_cast_or_null<llvm::Instruction>(pta.objs[o].site);
        return instr ? p.getInstrId(instr) : ~0u;
    };

    _objNames.resize(pta.objs.size());
    for (uint32_t o=0; o < pta.objs.size(); o++) {
        const PtsObj &po = pta.objs[o];
        const GraphNode *n = po.site ? _nodeMgr.find(po.site) : nullptr;
        auto *alloca = dynamic_cast<const AllocaNode*>(n);

        std::string v = po.kind == ObjectKind::HEAP ? "heap " + loc(siteInstr(o), instrs)
            : alloca ? (alloca->hasVariable() ? alloca->getName() : "")
            : n && !llvm::isa<llvm::Instruction>(po.site) ? n->getName() : "";

        _objNames[o] = llvm::StringRef(v).trim().empty() || v == "heap " ?
            std::string(objectKindName(po.kind)) + " " + std::to_string(o) : v;
    }

    for (uint32_t o = 0; o < pta.objs.size(); o++) {
        const PtsObj &po = pta.objs[o];
        std::string key = "O:" + std::to_string(o);

        auto *site = llvm::dyn_cast_or_null<llvm::Instruction>(po.site);
        auto *func = llvm::dyn_cast_or_null<llvm::Function>(po.site);

        std::string kind = objectKindName(po.kind);
        std::string location = site ? loc(siteInstr(o), instrs) : getNodeLoc(po.site);

        Properties props = display(
            _objNames[o],
            _objNames[o].rfind(kind, 0) == 0 ? "" : kind + " " + _objNames[o],
            location
        );

        Properties memProps{
            {"kind", std::string(objectKindName(po.kind))},
            {"site", str(pta.getObjectName(o))},
            {"singleton", po.singleton},
            {"collapsed", po.collapsed},
        };

        props.insert(props.end(), memProps.begin(), memProps.end());

        _data.node("MemoryObject", key, props);

        if (uint32_t i=siteInstr(o); i != ~0u) {
            if (i < instrs.size() && _nodeMgr.find(instrs[i]))
                _data.edge("ALLOCATED_AT", "MemoryObject", key, "Instruction", "I:" + std::to_string(i));
        } else if (po.site && llvm::isa<llvm::GlobalValue>(po.site)) {
            toValue("ALLOCATED_AT", "MemoryObject", key, po.site);
        }
    }

    for (uint32_t l=0; l < pta.locs.size(); l++) {
        uint64_t offset = pta.locs[l].offset;
        Properties props = display(
            locName(l),
            offset ? _objNames[pta.locs[l].objectId] + " + " + std::to_string(offset) + " bytes" : ""
        );
        props.push_back({"offset", int64_t(offset)});

        _data.node("Location", "L:" + std::to_string(l), props);
        _data.edge("FIELD_OF", "Location", "L:" + std::to_string(l), "MemoryObject", "O:" + std::to_string(pta.locs[l].objectId));
    }

    for (const Access &a : locks.getAccesses().all()) {
        for (uint32_t l : a.locations) {
            Properties props{{"atomic", a.atomic}, {"size", int64_t(a.size)}};
            if (a.isRead)
                _data.edge("READS", "Instruction", "I:" + std::to_string(a.instr), "Location", "L:" + std::to_string(l), props);
            if (a.isWrite)
                _data.edge("WRITES", "Instruction", "I:" + std::to_string(a.instr), "Location", "L:" + std::to_string(l), props);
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
    const auto &instrs = p.getInstructions();

    auto getArgOf = [&](const SyncEvent &e, Role r) -> const llvm::Value* {
        auto *cb = llvm::dyn_cast<llvm::CallBase>(instrs[e.instr]);
        if (!cb || !e.op || !(*e.op)[r]) return nullptr;

        const ArgRef &a = *(*e.op)[r];
        return a.index < cb->arg_size() ? cb->getArgOperand(a.index) : nullptr;
    };

    for (const Thread &t : tr.getAllThreads()) {
        std::string key = "T:" + std::to_string(t.id);
        uint32_t entry = t.entries.empty() ? ~0u : t.entries[0];
        std::string location = t.site != ~0u ? loc(t.site, instrs) : "";

        std::string entryStr = entry == ~0u ? "" : funcName(p.getFunctions()[entry].f);
        std::string locStr = location.empty() ? "" : ", spawned at " + location;
        std::string countStr = t.m == Count::W ? " , many instances" : "";

        Properties props = display(
            threadName(t.id, tr, p),
            "thread " + std::to_string(t.id) + ": "
                + entryStr + locStr + countStr,
            location
        );

        Properties threadProps = {
            {"entry", str(entry == ~0u ? "" : p.getFunctions()[entry].f->getName().str())},
            {"mu", std::string(t.m == Count::W ? "w" : "1")},
            {"fullJoin", t.fullJoin},
            {"groupJoined", t.aggregateJoined},
            {"recursive", t.recursive},
        };

        props.insert(props.end(), threadProps.begin(), threadProps.end());
        _data.node("Thread", key, props);

        for (uint32_t b : t.joinBarrier)
            toInstr("JOIN_BARRIER", "Thread", key, b);
        if (t.site != ~0u)
            toInstr("SPAWNED_AT", "Thread", key, t.site);
        if (t.parent != ~0u)
            _data.edge("CHILD_OF", "Thread", key, "Thread", "T:" + std::to_string(t.parent));
        for (uint32_t f : t.entries)
            _data.edge("ENTRY", "Thread", key, "Function", getNodeNameOf(p.getFunctions()[f].f)->key);
    }

    for (uint32_t k=0; k < events.size(); k++) {
        const SyncEvent &e = events[k];
        std::string key = "S:" + std::to_string(k);

        std::string actor = "";
        if (e.kind == SyncKind::SPAWN) {
            for (const SpawnInfo &s : pta.spawns) {
                if (s.site == e.instr && !s.routines.empty())
                    actor = funcName(*s.routines.begin());
            }
        } else if (e.lockLocation != ~0u || !e.locations.empty()) {
            uint32_t lockIdx = e.lockLocation != ~0u ? e.lockLocation : *e.locations.begin();
            actor = locName(lockIdx);
        }

        std::string name = std::string(syncKindName(e.kind)) + (actor.empty() ? "" : " " + actor);
        std::string location = loc(e.instr, instrs);

        Properties props = display(
            name,
            name + (location.empty() ? "" : ", " + location) + " in "
                + funcName(instrs[e.instr]->getFunction())
                + (e.op ? " (" + e.op->symbol + ")" : ""),
            location
        );

        Properties syncProps{
            {"kind", syncKindName(e.kind)},
            {"step", int64_t(e.step)},
            {"strong", e.strong},
            {"singleCallee", e.hasSingleCallee},
            {"row", str(e.op ? e.op->symbol : "")},
        };

        props.insert(props.end(), syncProps.begin(), syncProps.end());

        _data.node("SyncEvent", key, props);
        toInstr("AT", "SyncEvent", key, e.instr);

        for (uint32_t l : e.locations) {
            _data.edge("ON", "SyncEvent", key, "Location", "L:" + std::to_string(l), {
                {"lock", l == e.lockLocation}
            });
        }

        // Sync Event handler:
        if (e.kind == SyncKind::JOIN) {
            for (const Thread &t : tr.getAllThreads())
                if (mayJoin(e, t))
                    _data.edge("JOINS", "SyncEvent", key, "Thread", "T:" + std::to_string(t.id));
            toValue("THREAD_HANDLE", "SyncEvent", key, getArgOf(e, Role::HANDLE_IN));
        }

        if (e.kind == SyncKind::SPAWN) {
            for (const SpawnInfo &s : pta.spawns) {
                if (s.site == e.instr)
                    for (const llvm::Function *f : s.routines)
                        _data.edge("THREAD_ROUTINE", "SyncEvent", key, "Function", getNodeNameOf(f)->key);
            }
            toValue("THREAD_DATA", "SyncEvent", key, getArgOf(e, Role::DATA));
            toValue("THREAD_HANDLE", "SyncEvent", key, getArgOf(e, Role::HANDLE_OUT));
        }

        if (e.kind == SyncKind::LOCK || e.kind == SyncKind::TRYLOCK || e.kind == SyncKind::RDLOCK)
            toValue("LOCK", "SyncEvent", key, getArgOf(e, Role::OBJECT));
        if (e.kind == SyncKind::UNLOCK)
            toValue("UNLOCK", "SyncEvent", key, getArgOf(e, Role::OBJECT));
    }
}

void GraphExport::createRC11() {
    const ProgramAnalysis &p = _analysis.program();
    const ThreadResolver &tr = _analysis.threads();
    const MemoryModel &mm = _analysis.memory();
    const MayRelations &may = _analysis.may();
    const std::vector<SyncEvent> &events = _analysis.syncEvents();
    const Lockset &locks = _analysis.locks();
    const auto &instrs = p.getInstructions();

    llvm::DenseMap<uint32_t, const Access*> accessAt;
    for (const Access &a : locks.getAccesses().all())
        accessAt[a.instr] = &a;

    llvm::DenseMap<uint32_t, std::pair<uint32_t, uint32_t>> eventsAt;
    for (const MemoryEvent &e : mm.getEvents()) {
        std::string key = "E:" + std::to_string(e.id);
        std::string actor = "";
        std::string name = getShortMemName(unsigned(e.kind));
        std::string location = loc(e.instr, instrs);
        std::string threads = "";

        llvm::AtomicOrdering mode = e.kind == EventKind::WRITE ? e.wMode : e.rMode;
        if (mode != llvm::AtomicOrdering::NotAtomic)
            name += std::string("(") + orderName(mode) + ")";

        if (e.kind == EventKind::START || e.kind == EventKind::EXIT) { // thread related
            if (!e.threads.empty())
                actor = threadName(*e.threads.begin(), tr, p);
        }

        else if (const Access *a = e.instr != ~0u ? accessAt.lookup(e.instr) : nullptr; a && !a->locations.empty()) {
            actor = locName(*a->locations.begin());
        }

        else if (e.instr != ~0u) {
            if (auto *cb = llvm::dyn_cast<llvm::CallBase>(instrs[e.instr])) {
                if (const auto *callee = cb->getCalledFunction())
                    actor = funcName(callee);
            }
        }

        if (!actor.empty())
            name += " " + actor;

        for (uint32_t t : e.threads)
            threads += (threads.empty() ? "" : ", ") + threadName(t, tr, p);

        Properties props = display(
            name,
            name + (location.empty() ? "" : ", " + location) 
                + (threads.empty() ? "" : " [" + threads + "]"),
            location
        );

        Properties memProps{
            {"kind", std::string(eventTypeName(e.kind))},
            {"rMode", std::string(orderName(e.rMode))},
            {"wMode", std::string(orderName(e.wMode))},
            {"value", e.constVal ? PropValue{int64_t(*e.constVal)} : PropValue{}}
        } ;
        props.insert(props.end(), memProps.begin(), memProps.end());

        _data.node("MemoryEvent", key, props);

        if (e.instr != ~0u) {
            toInstr("EVENT_OF", "MemoryEvent", key, e.instr);
            auto [it, fresh] = eventsAt.try_emplace(e.instr, e.id, e.id);
            if (!fresh) {
                it->second.first = std::min(it->second.first, e.id);
                it->second.second = std::max(it->second.second, e.id);
            }
        }

        for (uint32_t t : e.threads)
            _data.edge("RUNS_IN", "MemoryEvent", key, "Thread", "T:" + std::to_string(t));
    }

    for (const MemoryEdge &e : mm.getEdges()) {
        Properties props;
        if (e.rel == Relations::SW)
            props = {
                {"fromThread", opt(e.fromThread)},
                {"toThread", opt(e.toThread)},
            };

        _data.edge(mustRelName(e.rel), "MemoryEvent", "E:" + std::to_string(e.from),
            "MemoryEvent", "E:" + std::to_string(e.to), props);
    }

    for (const MayEdge &e : may.getEdges()) {
        auto from = eventsAt.find(e.from);
        auto to = eventsAt.find(e.to);

        if (from == eventsAt.end() || to == eventsAt.end())
            continue;

        _data.edge(mayRelName(e.rel), "MemoryEvent", "E:" + std::to_string(from->second.first),
            "MemoryEvent", "E:" + std::to_string(to->second.second));
    }
}

void GraphExport::createRAFindings() {
    const PointsToAnalysis &pta = _analysis.pointsTo();
    const auto &races = _analysis.races();
    const auto &atomicity = _analysis.atomicity();

    for (uint32_t k=0; k < races.size(); k++) {
        std::string key = "R:" + std::to_string(k);
        _data.node("Finding:Race", key, getFindingProps(races[k], "race"));

        addWitness(races[k], key);
    }

    for (uint32_t k=0; k < atomicity.size(); k++) {
        std::string key = "A:" + std::to_string(k);
        _data.node("Finding:Atomicity", key, getFindingProps(atomicity[k], "atomicity"));

        addWitness(atomicity[k], key);
    }
}

void GraphExport::createDLFindings() {
    const ProgramAnalysis &p = _analysis.program();
    const ThreadResolver &tr = _analysis.threads();
    const LockOrder &order = _analysis.lockOrder();
    const Lockset &locks = _analysis.locks();
    const auto &instrs = p.getInstructions();

    auto lockOrder = [&](const std::string &key, uint32_t from, uint32_t to,
        uint32_t at, uint32_t via, uint32_t thread, bool mustHeld) {

        std::string location = loc(at, instrs);
        std::string atName = (location.empty() ? "" : " at " + location);
        std::string threadStr = (thread != ~0u ? " (" + threadName(thread, tr, p) + ")" :  "");

        Properties props = display(
            locName(from) + "->" + locName(to), "holds " + locName(from) + ", takes " + 
            locName(to) + atName + threadStr,
            location
        );

        props.push_back({"mustHeld", mustHeld});
        _data.node("LockOrder", key, props);
        _data.edge("FROM", "LockOrder", key, "Location", "L:" + std::to_string(from));
        _data.edge("TO", "LockOrder", key, "Location", "L:" + std::to_string(to));
        
        toInstr("AT", "LockOrder", key, at);
        if (via != ~0u && via != at)
            toInstr("VIA", "LockOrder", key, via);

        if (thread != ~0u)
            _data.edge("IN_THREAD", "LockOrder", key, "Thread", "T:" + std::to_string(thread));
    };

    for (uint32_t k=0; k < order.edges().size(); k++) {
        const LockEdge &e = order.edges()[k];
        lockOrder("LE:" + std::to_string(k), e.from, e.to, e.at, e.via, e.thread, e.mustHeld.test(e.from));
    }

    uint32_t relockKey = order.edges().size();
    for (uint32_t k=0; k < _analysis.deadlocks().size(); k++) {
        const Finding &f = _analysis.deadlocks()[k];
        std::string key = "D:" + std::to_string(k);

        bool relock = f.form == DeadlockType::RELOCK;
        Properties props = getFindingProps(f, "deadlock");

        Properties deadlockProps{
            {"form", std::string(relock ? "relock" : "cycle")},
            {"instances", int64_t(f.cycles)},
            {"length", int64_t(relock ? 1 : f.lockEdges.size())}
        };
        props.insert(props.end(), deadlockProps.begin(), deadlockProps.end());

        _data.node("Finding:Deadlock", key, props);
        addWitness(f, key);

        // re-entrant:
        if (relock) {
            const WitnessAccess &takes = f.accesses.back();
            std::string le = "LE:" + std::to_string(relockKey++);
            uint32_t lock = takes.locations.front();
            uint32_t threadId = takes.threads.empty() ? ~0u : takes.threads.front();

            lockOrder(le, lock, lock, takes.instr, ~0u, threadId, true);
            _data.edge("CYCLE", "Finding", key, "LockOrder", le, {{"step", int64_t(0)}});
        }

        // cycles:
        for (uint32_t i=0; i < f.lockEdges.size(); i++)
            _data.edge("CYCLE", "Finding", key, "LockOrder",
                "LE:" + std::to_string(f.lockEdges[i]), {{"step", int64_t(i)}});
    }
}

Properties GraphExport::getFindingProps(const Finding &f, const char *kind) const {
    const LockOrder &order = _analysis.lockOrder();

    std::string name;
    std::string title;

    if (f.type == FindingType::DEADLOCK) {
        std::string locks;
        if (f.form == DeadlockType::RELOCK) {
            locks = locName(f.accesses.back().locations.front());
        } else {
            for (uint32_t e : f.lockEdges)
                locks += locName(order.edges()[e].from) + "->";
            locks += locName(order.edges()[f.lockEdges[0]].from);
        }

        name = std::string(f.form == DeadlockType::RELOCK ? "relock " : "deadlock ") + locks;
        title = name + ": " + f.where;
    } else {
        std::string on = f.object != ~0u ? _objNames[f.object] : "?";
        name = std::string(kind) + " " + on;
        title = std::string(kind) + " on " + on + ": " + f.where;
    }

    if (f.ffi)
        title += ", crosses languages";

    Properties props = display(
        name,
        title,
        f.accesses.empty() ? "" : loc(f.accesses.front().instr, _analysis.program().getInstructions())
    );

    Properties findProps{
        {"kind", std::string(kind)},
        {"where", f.where},
        {"boundary", f.ffi},
        {"mayAlias", (f.flags & MAY_ALIAS) != 0},
        {"summary", (f.flags & SUMMARY_OBJ) != 0},
        {"mayLocked", (f.flags & MAY_LOCKED) != 0},
        {"mayHeld", (f.flags & MAY_HELD) != 0},
        {"unmodeled", (f.flags & UNMODELED) != 0},
    };

    props.insert(props.end(), findProps.begin(), findProps.end());
    return props;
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
    if (llvm::isa<GlobalValue>(v)) return {"Global", "N" + id};

    return {"Value", "N:" + id};
}

void GraphExport::toValue(llvm::StringRef type, llvm::StringRef fromLabel, const std::string &from, 
    const llvm::Value *v, Properties props) {

    if (const Name *n = getNodeNameOf(v))
        _data.edge(type, fromLabel, from, n->label, n->key, std::move(props));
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
    const auto &instrs = _analysis.program().getInstructions();
    return instr < instrs.size() && _nodeMgr.find(instrs[instr]);
}

std::string GraphExport::locName(uint32_t loc) const {
    const PointsToAnalysis &pta = _analysis.pointsTo();
    if (loc >= pta.locs.size())
        return std::string("?");

    uint64_t offset = pta.locs[loc].offset;
    return _objNames[pta.locs[loc].objectId] + (offset ? "+" + std::to_string(offset) : "");
};

void GraphExport::addCrossing(const char *type, uint32_t i, const llvm::Function &a,
    const llvm::Function &b, Properties props) {
    const OperationIndex &index = _analysis.operations();

    const Name *to = getNodeNameOf(&b);

    if (!to || !_analysis.crossesLanguage(a, b))
        return;

    props.insert(props.begin(), {
        {"fromLanguage", std::string(languageName(index.getLanguage(a)))},
        {"toLanguage", std::string(languageName(index.getLanguage(b)))},
    });

    _data.edge(type, "Instruction", instKey(i), to->label, to->key, props);
}

std::string GraphExport::getNodeLoc(const llvm::Value *v) const {
    const GraphNode *n = v ? _nodeMgr.find(v) : nullptr;
    if (!n)
        return "";

    auto it = n->getProperties().find(NodeProperty::LOC);
    return it == n->getProperties().end() ? "" : std::string(toStringView(it->second));
}

void GraphExport::addWitness(const Finding &f, const std::string &key) {
    const PointsToAnalysis &pta = _analysis.pointsTo();

    if (f.object != ~0u)
        _data.edge("ON_OBJECT", "Finding", key, "MemoryObject", "O:" + std::to_string(f.object));

    llvm::DenseSet<uint32_t> seen;
    std::set<std::tuple<unsigned int, uint32_t, uint32_t, uint32_t>> seenCross;

    for (const WitnessAccess &w : f.accesses) {
        Properties props{
            {"role", std::string(roleNames((unsigned int)w.role))}
        };

        if (w.step != ~0u)
            props.push_back({"step", int64_t(w.step)});

        Properties writeProps = props;
        if (w.step == ~0u)
            writeProps.insert(writeProps.end(), {
                {"write", w.isWrite},
                {"atomic", w.atomic}
            });

        toInstr("WITNESS", "Finding", key, w.instr, writeProps);

        for (uint32_t t : w.threads)
            _data.edge("BY_THREAD", "Finding", key, "Thread", "T:" + std::to_string(t), props);

        for (uint32_t l : w.locations) {
            if ((f.object == ~0u || pta.locs[l].objectId == f.object) && seen.insert(l).second)
                _data.edge("ON_LOCATION", "Finding", key, "Location", "L:" + std::to_string(l));
        }

        // this one is prone to duplicate edges, which is why we keep seen here.
        for (const Crossing &x : w.crossings) {
            if (!seenCross.insert({unsigned(w.role), w.step, x.instr, x.thread}).second)
                continue;

            Properties crossProps = props;
            crossProps.insert(crossProps.end(), {
                {"thread", int64_t(x.thread)},
                {"fromLanguage", std::string(languageName(x.from))},
                {"toLanguage", std::string(languageName(x.to))},
                {"kind", std::string(x.spawn ? "spawn" : "call")},
            });
            toInstr("VIA_BOUNDARY", "Finding", key, x.instr, crossProps);
        }
    }
}
