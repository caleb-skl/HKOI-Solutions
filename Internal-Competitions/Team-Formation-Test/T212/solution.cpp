#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
const int64 NEG = (int64)-4e18;

struct DSU {
    vector<int> p, r;
    DSU(int n = 0) { init(n); }
    void init(int n) { p.resize(n); r.assign(n, 0); iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (r[a] < r[b]) swap(a, b);
        p[b] = a;
        if (r[a] == r[b]) r[a]++;
    }
};

struct Arc { int u, v; int64 w; };

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, HF, HT, D;
    if (!(cin >> N >> HF >> HT >> D)) return 0;
    DSU dsu(N + 1);
    vector<pair<int,int>> freeEdges;
    for (int i = 0; i < HF; i++) { int u, v; cin >> u >> v; dsu.unite(u, v); }
    struct Toll { int u, v; int64 t; };
    vector<Toll> tolls;
    vector<char> compHasToll(N + 1, 0);
    for (int i = 0; i < HT; i++) {
        int u, v; int64 t; cin >> u >> v >> t;
        tolls.push_back({u, v, t});
        compHasToll[dsu.find(u)] = 1;
        compHasToll[dsu.find(v)] = 1;
    }
    struct Order { int x, y; int64 r; };
    vector<Order> orders;
    orders.reserve(D);
    for (int i = 0; i < D; i++) { int x, y; int64 r; cin >> x >> y >> r; orders.push_back({x, y, r}); }

    int startComp = dsu.find(1);
    // core components: incident to a toll edge, plus the start component
    unordered_map<int,int> coreId;
    vector<int> coreComps;
    auto addCore = [&](int comp) {
        if (!coreId.count(comp)) { coreId[comp] = (int)coreComps.size(); coreComps.push_back(comp); }
    };
    addCore(startComp);
    for (int c = 1; c <= N; c++) if (compHasToll[c] && dsu.find(c) == c) addCore(c);
    int C = coreComps.size();
    int S = coreId[startComp];

    // reachability among core comps through toll edges (for same-comp orders)
    DSU tollDSU(C);
    vector<Arc> arcs;
    for (auto& e : tolls) {
        int cu = coreId[dsu.find(e.u)], cv = coreId[dsu.find(e.v)];
        arcs.push_back({cu, cv, -e.t});
        arcs.push_back({cv, cu, -e.t});
        tollDSU.unite(cu, cv);
    }
    // all-pairs shortest toll distances among core comps (Dijkstra from each)
    vector<vector<pair<int,int64>>> tollAdj(C);
    for (auto& e : tolls) {
        int cu = coreId[dsu.find(e.u)], cv = coreId[dsu.find(e.v)];
        tollAdj[cu].push_back({cv, e.t});
        tollAdj[cv].push_back({cu, e.t});
    }
    const int64 INF = (int64)4e18;
    vector<vector<int64>> cdist(C, vector<int64>(C, INF));
    vector<int64> dd(C);
    vector<char> done(C);
    for (int s = 0; s < C; s++) {
        fill(dd.begin(), dd.end(), INF);
        fill(done.begin(), done.end(), 0);
        dd[s] = 0;
        using pli = pair<int64,int>;
        priority_queue<pli, vector<pli>, greater<pli>> pq;
        pq.push({0, s});
        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (done[u]) continue;
            done[u] = 1;
            cdist[s][u] = d;
            for (auto& [v, w] : tollAdj[u]) if (dd[v] > d + w) { dd[v] = d + w; pq.push({dd[v], v}); }
        }
    }
    // orders: arc weight = R - dist(Xcomp, Ycomp) (deliver along a shortest route)
    vector<tuple<int,int,int64>> orderArcs;
    for (auto& o : orders) {
        int cx = dsu.find(o.x), cy = dsu.find(o.y);
        if (cx == cy) {
            auto it = coreId.find(cx);
            if (it != coreId.end() && tollDSU.find(it->second) == tollDSU.find(S)) {
                cout << "YES\n";
                return 0;
            }
            continue;
        }
        auto ix = coreId.find(cx), iy = coreId.find(cy);
        if (ix == coreId.end() || iy == coreId.end()) continue; // unreachable peripheral endpoint
        int64 d = cdist[ix->second][iy->second];
        if (d >= INF/2) continue; // cannot travel between the components
        orderArcs.push_back({ix->second, iy->second, o.r - d});
    }
    // dedupe order arcs: keep max R per (u, v)
    sort(orderArcs.begin(), orderArcs.end());
    for (size_t i = 0; i < orderArcs.size(); ) {
        size_t j = i;
        int64 best = get<2>(orderArcs[i]);
        while (j < orderArcs.size() && get<0>(orderArcs[j]) == get<0>(orderArcs[i]) && get<1>(orderArcs[j]) == get<1>(orderArcs[i])) {
            best = max(best, get<2>(orderArcs[j]));
            j++;
        }
        arcs.push_back({get<0>(orderArcs[i]), get<1>(orderArcs[i]), best});
        i = j;
    }
    // Bellman-Ford longest path from S; a still-relaxable arc in round C means
    // a positive cycle is reachable -> unbounded profit.
    vector<int64> dist(C, NEG);
    dist[S] = 0;
    for (int round = 0; round < C; round++) {
        bool changed = false;
        for (auto& e : arcs) {
            if (dist[e.u] != NEG && dist[e.u] + e.w > dist[e.v]) {
                dist[e.v] = dist[e.u] + e.w;
                changed = true;
                if (round == C - 1) {
                    cout << "YES\n";
                    return 0;
                }
            }
        }
        if (!changed) break;
    }
    int64 ans = 0;
    for (int64 d : dist) ans = max(ans, d);
    cout << "NO\n" << ans << "\n";
    return 0;
}
