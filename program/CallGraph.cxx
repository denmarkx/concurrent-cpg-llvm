#include "program/CallGraph.h"

#include "llvm/ADT/STLExtras.h"
#include "llvm/Support/raw_ostream.h"
#include <algorithm>
#include <utility>

void CallGraph::addEdge(uint32_t caller, uint32_t callee, uint32_t site, bool viaPrimitive) {
    CallEdge e{caller, callee, site, viaPrimitive};
    out[caller].push_back(e);
    in[callee].push_back(e);
    atSite[site].push_back(e);
}

void CallGraph::finish() {
    tarjan();

    std::reverse(sccs.begin(), sccs.end());
    sccIndex.assign(out.size(), 0);
    recursive.resize(out.size());

    for (uint32_t k = 0; k < sccs.size(); k++) {
        bool rec = sccs[k].size() > 1 || llvm::any_of(out[sccs[k][0]],
            [&](const CallEdge &e) { 
              return e.callee == sccs[k][0]; 
        });

        for (uint32_t f : sccs[k]) {
            sccIndex[f] = k;
            if (rec)
                recursive.set(f);
        }
    }
}

void CallGraph::tarjan() {
    uint32_t n = out.size();
    uint32_t counter = 0;

    std::vector<uint32_t> index(n, ~0u);
    std::vector<uint32_t> low(n, 0);

    std::vector<bool> onStack(n, false);
    std::vector<uint32_t> stack;

    std::vector<std::pair<uint32_t, uint32_t>> work;
    sccs.clear();

    auto visit = [&](uint32_t v) {
      index[v] = low[v] = counter++;
      stack.push_back(v);
      onStack[v] = true;
      work.push_back({v, 0});
    };

    for (uint32_t root = 0; root < n; ++root) {
        if (index[root] != ~0u)
            continue;

        visit(root);

        while (!work.empty()) {
            uint32_t v = work.back().first;
            uint32_t &k = work.back().second;
            if (k < out[v].size()) {
                uint32_t w = out[v][k++].callee;
                if (index[w] == ~0u)
                    visit(w);
                else if (onStack[w])
                  low[v] = std::min(low[v], index[w]);
                continue;
            }

            // root:
            if (low[v] == index[v]) {
                std::vector<uint32_t> scc;
                uint32_t w;
                do {
                    w = stack.back();
                    stack.pop_back();
                    onStack[w] = false;
                    scc.push_back(w);
                } while (w != v);
                sccs.push_back(std::move(scc));
            }

            work.pop_back();
            if (!work.empty()) {
                uint32_t parent = work.back().first;
                low[parent] = std::min(low[parent], low[v]);
            }
        }
    }
}

llvm::BitVector CallGraph::closure(llvm::ArrayRef<uint32_t> roots) const {
    llvm::errs() << "out.size = " << out.size() << "\n";
    llvm::BitVector seen(out.size());
    std::vector<uint32_t> stack(roots.begin(), roots.end());

    while (!stack.empty()) {
        uint32_t f = stack.back();
        stack.pop_back();

        if (seen.test(f))
            continue;

        seen.set(f);

        for (const CallEdge &e : out[f])
            if (!e.viaPrimitive)
                stack.push_back(e.callee);
    }

    return seen;
}
