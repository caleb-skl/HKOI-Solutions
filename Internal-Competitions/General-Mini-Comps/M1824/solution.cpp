// M1824 Internal Network
// Two candidate structures:
//  - cables only: the cable MST (if the cables connect all offices);
//  - premium offices: an MST over the cables plus a hub node 0 whose
//    edge (0, i) of weight c_i means "upgrade office i" (premium
//    offices form a clique through the hub).  A hub solution is valid
//    only with hub degree 0 or >= 2 -- a single premium office gains
//    nothing.  Degree 0 cannot occur in a spanning tree of the hub
//    graph, and if the hub MST has degree exactly 1, removing its hub
//    edge leaves a cable spanning tree of cost T* - c_x, while every
//    degree >= 2 solution is a hub spanning tree and so costs >= T*;
//    hence in the degree-1 case the cable MST is at least as good as
//    any premium solution.  So the answer is min(cable MST, hub MST
//    when its degree is >= 2).  Upgrading every office always works,
//    so an answer always exists.
#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p, r;
    DSU(int n = 0) { init(n); }
    void init(int n) { p.resize(n); r.assign(n, 0); iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (r[a] < r[b]) swap(a, b);
        p[b] = a;
        if (r[a] == r[b]) r[a]++;
        return true;
    }
};

struct Edge {
    long long w;
    int u, v;
    bool hub;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<long long> c(N + 1);
    for (int i = 1; i <= N; i++) cin >> c[i];
    vector<Edge> cables;
    cables.reserve(M);
    for (int i = 0; i < M; i++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        cables.push_back({w, u, v, false});
    }
    sort(cables.begin(), cables.end(), [](const Edge& a, const Edge& b) { return a.w < b.w; });
    const long long INFLL = (long long)4e18;
    // Cable-only MST
    long long cableAns = INFLL;
    {
        DSU d(N + 1);
        long long tot = 0;
        int used = 0;
        for (auto& e : cables)
            if (d.unite(e.u, e.v)) { tot += e.w; if (++used == N - 1) break; }
        if (used == N - 1) cableAns = tot;
        if (N == 1) cableAns = 0;
    }
    // Hub MST
    vector<Edge> edges = cables;
    for (int i = 1; i <= N; i++) edges.push_back({c[i], 0, i, true});
    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) { return a.w < b.w; });
    DSU dsu(N + 1);
    long long total = 0;
    int hubDeg = 0, usedE = 0;
    for (auto& e : edges) {
        if (dsu.unite(e.u, e.v)) {
            total += e.w;
            if (e.hub) hubDeg++;
            if (++usedE == N) break;
        }
    }
    long long ans = cableAns;
    if (hubDeg >= 2) ans = min(ans, total);
    cout << ans << "\n";
    return 0;
}
