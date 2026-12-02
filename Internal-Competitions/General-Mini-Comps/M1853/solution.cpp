// M1853 Node Removal (file I/O: node.in / node.out)
// The samples show the required output for node i is its degree in
// the FULL filled graph (the chordal completion under the elimination
// order 1..N): sample 1 gives node 2 degree 4, counting its filled
// neighbour 1 as well as 3, 5, 6, although node 1 is already removed
// when node 2 is processed.  A pair (i, k) is a filled edge iff some
// original path joins them with all internal nodes < min(i, k).
// With S_j = component of j in the original graph induced on {1..j}:
//   later filled neighbours:  FL(j) = { k > j : N(k) meets S_j }
//   earlier filled neighbours: EF(j) = { h < j : N(j) meets S_h }
// FL sizes come from a DSU sweep whose components carry small-to-large
// merged boundary sets (hash set + lazy purge heap).  For EF, note
// h in EF(j) iff S_h contains an earlier neighbour of j; the times h
// with w in S_h are exactly the ancestor times of w's representative
// in the DSU merge tree, so EF(j) is the size of a union of ancestor
// chains, evaluated with the virtual-tree formula (sum of chain
// lengths minus LCA overlaps) using binary lifting.
#include <bits/stdc++.h>
using namespace std;

static uint64_t splitmix64(uint64_t x) {
    x += 0x9E3779B97F4A7C15ULL;
    x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ULL;
    x = (x ^ (x >> 27)) * 0x94D049BB133111EBULL;
    return x ^ (x >> 31);
}
struct IntHash {
    size_t operator()(int x) const { return splitmix64((uint64_t)(uint32_t)x); }
};

struct Comp {
    unordered_set<int, IntHash>* set = nullptr;
    priority_queue<int, vector<int>, greater<int>>* heap = nullptr;
};

struct DSU {
    vector<int> p;
    DSU(int n = 0) { init(n); }
    void init(int n) { p.resize(n + 1); iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("node.in", "r", stdin)) return 0;
    if (!freopen("node.out", "w", stdout)) return 0;
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<vector<int>> earlier(N + 1), later(N + 1);
    for (int i = 0; i < M; i++) {
        int u, v;
        cin >> u >> v;
        if (u < v) { later[u].push_back(v); earlier[v].push_back(u); }
        else { later[v].push_back(u); earlier[u].push_back(v); }
    }
    DSU dsu(N);
    vector<Comp> comp(N + 1);
    vector<long long> FL(N + 1, 0);
    // Merge tree: tree node ids 1..N are the leaves (used only when the
    // node merges nothing on arrival); internal nodes get fresh ids.
    int maxNodes = 2 * N + 5;
    vector<vector<int>> treeChildren(maxNodes);
    vector<int> treeTime(maxNodes, 0);
    for (int i = 1; i <= N; i++) treeTime[i] = i;
    vector<int> compTree(N + 1, 0), rep(N + 1, 0);
    for (int i = 1; i <= N; i++) compTree[i] = i;
    int tcnt = N;
    vector<int> roots;
    roots.reserve(1024);
    vector<int> seenStamp(N + 1, 0);
    int stamp = 0;
    for (int j = 1; j <= N; j++) {
        roots.clear();
        roots.push_back(j);
        seenStamp[j] = ++stamp;
        for (int w : earlier[j]) {
            int r = dsu.find(w);
            if (seenStamp[r] != stamp) {
                seenStamp[r] = stamp;
                roots.push_back(r);
            }
        }
        int base = roots[0];
        size_t bestSize = comp[base].set ? comp[base].set->size() : 0;
        for (size_t i = 1; i < roots.size(); i++) {
            size_t sz = comp[roots[i]].set ? comp[roots[i]].set->size() : 0;
            if (sz > bestSize) { bestSize = sz; base = roots[i]; }
        }
        if (!comp[base].set) {
            comp[base].set = new unordered_set<int, IntHash>();
            comp[base].heap = new priority_queue<int, vector<int>, greater<int>>();
        }
        auto* S = comp[base].set;
        auto* H = comp[base].heap;
        for (int r : roots) {
            if (r == base) continue;
            dsu.p[r] = base;
            if (!comp[r].set) continue;
            for (int k : *comp[r].set) {
                if (k > j && S->insert(k).second) H->push(k);
            }
            delete comp[r].set;
            delete comp[r].heap;
            comp[r].set = nullptr;
            comp[r].heap = nullptr;
        }
        dsu.p[j] = base;
        for (int k : later[j]) {
            if (S->insert(k).second) H->push(k);
        }
        while (!H->empty() && H->top() <= j) {
            int k = H->top(); H->pop();
            S->erase(k);
        }
        comp[base] = {S, H};
        FL[j] = (long long)S->size();
        // Merge tree bookkeeping
        if (roots.size() == 1) {
            rep[j] = j;
            compTree[base] = j;
        } else {
            int R = ++tcnt;
            treeTime[R] = j;
            for (int r : roots) {
                if (r == j) continue;
                treeChildren[R].push_back(compTree[r]);
            }
            rep[j] = R;
            compTree[base] = R;
        }
    }
    // Binary lifting + Euler tour on the merge tree (super-root = tcnt+1)
    int V = tcnt;
    int SR = ++tcnt;
    treeTime[SR] = INT_MAX;
    vector<char> isChild(V + 2, 0);
    for (int x = 1; x <= V; x++) for (int ch : treeChildren[x]) isChild[ch] = 1;
    for (int x = 1; x <= V; x++) if (!isChild[x]) treeChildren[SR].push_back(x);
    V = tcnt;
    const int LOG = 21;
    vector<array<int, 21>> up(V + 2);
    vector<int> depthT(V + 2, 0), tin(V + 2, 0), tout(V + 2, 0);
    for (int x = 0; x <= V + 1; x++) up[x].fill(0);
    treeTime[0] = INT_MAX;
    int timer = 0;
    vector<pair<int, int>> dfs = {{SR, 0}};
    up[SR][0] = 0;
    vector<int> itidx(V + 2, 0);
    while (!dfs.empty()) {
        int x = dfs.back().first;
        int& ci = dfs.back().second;
        if (ci == 0) {
            tin[x] = ++timer;
            for (int k = 1; k < LOG; k++) up[x][k] = up[up[x][k - 1]][k - 1];
        }
        if (ci < (int)treeChildren[x].size()) {
            int ch = treeChildren[x][ci++];
            depthT[ch] = depthT[x] + 1;
            up[ch][0] = x;
            dfs.push_back({ch, 0});
        } else {
            tout[x] = timer;
            dfs.pop_back();
        }
    }
    auto isAnc = [&](int a, int b) { return tin[a] <= tin[b] && tout[b] <= tout[a]; };
    function<int(int, int)> lca = [&](int a, int b) {
        if (isAnc(a, b)) return a;
        if (isAnc(b, a)) return b;
        for (int k = LOG - 1; k >= 0; k--) {
            int na = up[a][k];
            if (na && !isAnc(na, b)) a = na;
        }
        return up[a][0];
    };
    // f_i(x): number of ancestors of tree node x (including x) with time < i
    auto fcount = [&](int x, int i) -> long long {
        if (treeTime[x] >= i) return 0;
        long long cnt = 1;
        int cur = x;
        for (int k = LOG - 1; k >= 0; k--) {
            int na = up[cur][k];
            if (na && treeTime[na] < i) {
                cnt += 1LL << k;
                cur = na;
            }
        }
        return cnt;
    };
    vector<int> ws;
    for (int i = 1; i <= N; i++) {
        long long ef = 0;
        if (!earlier[i].empty()) {
            ws.clear();
            for (int w : earlier[i]) ws.push_back(rep[w]);
            sort(ws.begin(), ws.end(), [&](int a, int b) { return tin[a] < tin[b]; });
            for (size_t t = 0; t < ws.size(); t++) {
                ef += fcount(ws[t], i);
                if (t + 1 < ws.size()) ef -= fcount(lca(ws[t], ws[t + 1]), i);
            }
        }
        cout << FL[i] + ef << "\n";
    }
    return 0;
}
