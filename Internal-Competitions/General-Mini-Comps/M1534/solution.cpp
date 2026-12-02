// M1534 Edges in MST (Codeforces 160D)
// Kruskal by weight groups. For one weight group, contract the DSU
// components formed by lighter edges; in the contracted multigraph,
// an edge whose endpoints are already the same component is in no MST
// (0), a bridge is in every MST (2), and any other edge is in some
// MST (1). Then union the group's endpoints and continue.
#include <bits/stdc++.h>
using namespace std;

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

struct Edge {
    int u, v;
    int w;
    int idx;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<Edge> edges(M);
    for (int i = 0; i < M; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        --edges[i].u; --edges[i].v;
        edges[i].idx = i;
    }
    vector<int> ans(M, 0);
    vector<Edge> es = edges;
    sort(es.begin(), es.end(), [](const Edge& a, const Edge& b) { return a.w < b.w; });
    DSU dsu(N);
    int i = 0;
    vector<int> verts;
    vector<tuple<int, int, int>> ge; // (compU, compV, edgeIdx) for this group
    while (i < M) {
        int j = i;
        while (j < M && es[j].w == es[i].w) j++;
        ge.clear();
        verts.clear();
        for (int k = i; k < j; k++) {
            int cu = dsu.find(es[k].u), cv = dsu.find(es[k].v);
            if (cu == cv) {
                ans[es[k].idx] = 0;
            } else {
                ge.push_back({cu, cv, es[k].idx});
                verts.push_back(cu);
                verts.push_back(cv);
            }
        }
        if (!ge.empty()) {
            // coordinate-compress the components of this group
            sort(verts.begin(), verts.end());
            verts.erase(unique(verts.begin(), verts.end()), verts.end());
            int V = verts.size();
            vector<vector<pair<int, int>>> adj(V); // (to, localEdgeId)
            int E = ge.size();
            vector<pair<int, int>> ends(E);
            for (int e = 0; e < E; e++) {
                int cu = lower_bound(verts.begin(), verts.end(), get<0>(ge[e])) - verts.begin();
                int cv = lower_bound(verts.begin(), verts.end(), get<1>(ge[e])) - verts.begin();
                ends[e] = {cu, cv};
                adj[cu].push_back({cv, e});
                adj[cv].push_back({cu, e});
            }
            vector<char> isBridge(E, 0);
            vector<int> disc(V, -1), low(V, 0);
            int timer = 0;
            // iterative DFS for bridges in each connected component
            struct Frame { int v, parentEdge, nextIdx; };
            for (int s = 0; s < V; s++) {
                if (disc[s] != -1) continue;
                vector<Frame> st;
                st.push_back({s, -1, 0});
                disc[s] = low[s] = timer++;
                while (!st.empty()) {
                    Frame& f = st.back();
                    int v = f.v;
                    if (f.nextIdx < (int)adj[v].size()) {
                        auto [to, eid] = adj[v][f.nextIdx++];
                        if (eid == f.parentEdge) continue;
                        if (disc[to] != -1) {
                            low[v] = min(low[v], disc[to]);
                        } else {
                            disc[to] = low[to] = timer++;
                            st.push_back({to, eid, 0});
                        }
                    } else {
                        st.pop_back();
                        if (f.parentEdge != -1) {
                            int parent = st.empty() ? -1 : st.back().v;
                            if (parent != -1) {
                                low[parent] = min(low[parent], low[v]);
                                if (low[v] > disc[parent]) isBridge[f.parentEdge] = 1;
                            }
                        }
                    }
                }
            }
            for (int e = 0; e < E; e++) {
                int idx = get<2>(ge[e]);
                ans[idx] = isBridge[e] ? 2 : 1;
            }
        }
        for (int k = i; k < j; k++) dsu.unite(es[k].u, es[k].v);
        i = j;
    }
    for (int k = 0; k < M; k++) cout << ans[k] << "\n";
    return 0;
}
