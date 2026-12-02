#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

// T233 The World Tour.
// Decide whether a walk from 0 to N-1 visits P1 exactly C1 times and P2
// exactly C2 times (every occurrence in the vertex sequence counts).
//
// Structure (see README for the full case analysis):
//  * All visits to a vertex v lie in one contiguous block of the walk,
//    inside SCC(v): once a walk leaves an SCC it never returns.
//  * Inside a nontrivial SCC, a vertex on a cycle can be visited any
//    number of times >= 1 (enter on a simple path, loop on a simple
//    cycle through it, leave on a simple path); count 1 needs no cycle.
//  * If some Ci = 0 the walk must avoid Pi entirely, so that case is
//    decided inside the graph with Pi deleted.
//  * If SCC(P1) = SCC(P2), compress the inside-SCC walk to its sequence
//    of special visits. Hops P1->P2 and P2->P1 (interior avoiding both
//    specials) always exist; a hop Pi->Pi exists iff Pi lies on a cycle
//    avoiding Pj. The hop pattern gives exact conditions on (C1, C2).

namespace {

int n_;
vector<vector<int>> g_, rg_;

// Reachable set from src, skipping forbidden node (or -1) and skipping
// every vertex whose component equals forbComp (or -1 if unused).
vector<char> reach_from(int src, int forbNode, int forbComp,
                        const vector<int>& comp) {
    vector<char> vis(n_, 0);
    if (forbNode == src) return vis;
    if (forbComp >= 0 && comp[src] == forbComp) return vis;
    queue<int> q;
    vis[src] = 1;
    q.push(src);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int w : g_[u]) {
            if (w == forbNode) continue;
            if (forbComp >= 0 && comp[w] == forbComp) continue;
            if (!vis[w]) { vis[w] = 1; q.push(w); }
        }
    }
    return vis;
}

// Can src reach dst while avoiding node forb (forb may be -1)?
bool reach_avoid_node(int src, int dst, int forb) {
    if (src == forb || dst == forb) return false;
    if (src == dst) return true;
    return reach_from(src, forb, -1, vector<int>())[dst];
}

// Is v on a directed cycle in the graph with node forb removed?
// True iff some out-neighbour of v (other than forb) can reach v back
// without passing through forb.
bool cyclic_without(int v, int forb) {
    // Reverse BFS from v in G \ {forb}: set of vertices that reach v.
    vector<char> vis(n_, 0);
    queue<int> q;
    vis[v] = 1;
    q.push(v);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int w : rg_[u]) {
            if (w == forb) continue;
            if (!vis[w]) { vis[w] = 1; q.push(w); }
        }
    }
    for (int w : g_[v]) {
        if (w != forb && vis[w]) return true;
    }
    return false;
}

// SCCs of the full graph (iterative Kosaraju). Fills comp[] and returns
// the component sizes.
vector<int> scc_full(vector<int>& comp) {
    vector<char> used(n_, 0);
    vector<int> order;
    order.reserve(n_);
    vector<int> stack;
    vector<size_t> itidx;
    for (int s = 0; s < n_; s++) {
        if (used[s]) continue;
        stack.push_back(s);
        itidx.push_back(0);
        used[s] = 1;
        while (!stack.empty()) {
            int u = stack.back();
            size_t& i = itidx.back();
            if (i < g_[u].size()) {
                int w = g_[u][i++];
                if (!used[w]) {
                    used[w] = 1;
                    stack.push_back(w);
                    itidx.push_back(0);
                }
            } else {
                order.push_back(u);
                stack.pop_back();
                itidx.pop_back();
            }
        }
    }
    comp.assign(n_, -1);
    vector<int> sizes;
    queue<int> q;
    for (int i = n_ - 1; i >= 0; i--) {
        int s = order[i];
        if (comp[s] >= 0) continue;
        int cid = (int)sizes.size();
        int cnt = 0;
        comp[s] = cid;
        q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            cnt++;
            for (int w : rg_[u]) {
                if (comp[w] < 0) { comp[w] = cid; q.push(w); }
            }
        }
        sizes.push_back(cnt);
    }
    return sizes;
}

// Case exactly one of the counts is positive; the zero-count vertex
// `forb` must be avoided entirely, the other vertex `p` must be visited
// exactly c times. Decided inside G' = G \ {forb}.
bool one_positive(int forb, int p, long long c) {
    // Reachability inside G'.
    vector<char> from0 = reach_from(0, forb, -1, vector<int>());
    if (!from0[p]) return false;
    vector<char> fromP = reach_from(p, forb, -1, vector<int>());
    if (!fromP[n_ - 1]) return false;
    if (c == 1) return true;
    // c >= 2: p must lie on a cycle of G' to be visited repeatedly.
    return cyclic_without(p, forb);
}

} // namespace

bool tour_possible(int N, int M,
                   vector<int> U, vector<int> V,
                   int P1, int C1,
                   int P2, int C2) {
    n_ = N;
    g_.assign(N, {});
    rg_.assign(N, {});
    for (int i = 0; i < M; i++) {
        g_[U[i]].push_back(V[i]);
        rg_[V[i]].push_back(U[i]);
    }
    const int SRC = 0, DST = N - 1;
    long long c1 = C1, c2 = C2;

    if (c1 == 0 && c2 == 0) {
        // Avoid both special vertices entirely (manual BFS: two
        // forbidden vertices, which reach_from does not support).
        vector<char> vis(N, 0);
        if (SRC != P1 && SRC != P2) {
            queue<int> q;
            vis[SRC] = 1;
            q.push(SRC);
            while (!q.empty()) {
                int u = q.front(); q.pop();
                for (int w : g_[u]) {
                    if (w == P1 || w == P2) continue;
                    if (!vis[w]) { vis[w] = 1; q.push(w); }
                }
            }
        }
        return vis[DST];
    }
    if (c1 == 0) return one_positive(P1, P2, c2);
    if (c2 == 0) return one_positive(P2, P1, c1);

    // Both counts positive.
    vector<int> comp;
    vector<int> sizes = scc_full(comp);
    auto cyclic_full = [&](int v) { return sizes[comp[v]] > 1; };

    if (comp[P1] == comp[P2]) {
        // Joint case: both specials in one SCC.
        bool F1 = reach_avoid_node(SRC, P1, P2);
        bool F2 = reach_avoid_node(SRC, P2, P1);
        bool L1 = reach_avoid_node(P1, DST, P2);
        bool L2 = reach_avoid_node(P2, DST, P1);
        if (!((F1 || F2) && (L1 || L2))) return false;
        bool hop11 = cyclic_without(P1, P2);
        bool hop22 = cyclic_without(P2, P1);
        if (hop11 && hop22) {
            // Any visit sequence works, except when a single visit of
            // one type would have to be both the first and the last
            // special visit while the other type is also visited.
            if (c1 == 1 && c2 == 1) return (F1 && L2) || (F2 && L1);
            if (c1 == 1 && !F2 && !L2) return false;  // first=last=P1 forced
            if (c2 == 1 && !F1 && !L1) return false;  // first=last=P2 forced
            return true;
        }
        if (hop11) {
            // No "22" in the visit sequence: the C2 visits to P2 sit in
            // the C1+1 gaps around the C1 visits to P1 (leading gap,
            // C1-1 internal gaps, trailing gap), at most one per gap.
            // A forced first/last symbol fills or bans an end gap.
            long long need = 0, banned = 0;
            if (!F1) need += 1;    // first visit must be P2: leading gap filled
            if (!F2) banned += 1;  // first visit must be P1: leading gap empty
            if (!L1) need += 1;    // last visit must be P2: trailing gap filled
            if (!L2) banned += 1;  // last visit must be P1: trailing gap empty
            return c2 >= need && c2 <= (c1 + 1) - banned;
        }
        if (hop22) {
            // Symmetric: no "11"; C1 visits sit in the gaps of the
            // C2 visits to P2.
            long long need = 0, banned = 0;
            if (!F2) need += 1;
            if (!F1) banned += 1;
            if (!L2) need += 1;
            if (!L1) banned += 1;
            return c1 >= need && c1 <= (c2 + 1) - banned;
        }
        // Strict alternation of the special-visit sequence.
        if (c1 == c2 + 1) return F1 && L1;
        if (c2 == c1 + 1) return F2 && L2;
        if (c1 == c2) return (F1 && L2) || (F2 && L1);
        return false;
    }

    // Different SCCs: the two visit blocks appear in one of two orders.
    auto count_ok = [&](int p, long long c) {
        return c == 1 || cyclic_full(p);
    };
    if (!count_ok(P1, c1) || !count_ok(P2, c2)) return false;
    vector<char> fromP1 = reach_from(P1, -1, -1, comp);
    vector<char> fromP2 = reach_from(P2, -1, -1, comp);
    // Order P1-block then P2-block: the prefix 0 -> P1 must not enter
    // SCC(P2) at all (entering it would consume P2's only block early).
    bool order1 = reach_from(SRC, -1, comp[P2], comp)[P1]
                  && fromP1[P2] && fromP2[DST];
    bool order2 = reach_from(SRC, -1, comp[P1], comp)[P2]
                  && fromP2[P1] && fromP1[DST];
    return order1 || order2;
}
