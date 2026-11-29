// M2453 Adventure into the Unknown
//
// The roads are bidirectional and the graph is connected. Monsters
// appear on exactly one road segment, and the route is chosen
// afterwards, so a segment that lies on a cycle can always be
// avoided. For a pair of towns (u, v) the minimum shield is the
// maximum T_e over the bridges whose removal separates u from v
// (0 if there is none): contract the 2-edge-connected components
// into the bridge tree, and the quantity is the maximum edge
// weight on the tree path.
//
// For every component we need the sum, over all towns v, of the
// path maximum in the bridge tree. With f(u) = sum_v maxedge(u, v)
// and W the largest bridge weight, the layer-cake identity gives
// f(u) = N * W - G(u), where G(u) = integral_0^W cnt_t(u) dt and
// cnt_t(u) is the number of towns in u's component of the forest
// formed by bridge-tree edges of weight at most t. Processing the
// edges in increasing order with a DSU, each merge of a set X at
// weight w closes a segment worth cnt(X) * (w - formW(X)); a
// Kruskal reconstruction tree accumulates these values to the
// leaves in one DFS.
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

vector<ll> adventure(int N, int M, vector<int> U, vector<int> V, vector<ll> T) {
    vector<vector<pair<int,int>>> adj(N);
    for (int i = 0; i < M; i++) {
        adj[U[i]].push_back({V[i], i});
        adj[V[i]].push_back({U[i], i});
    }
    // Bridges, iterative DFS (lowlink).
    vector<int> disc(N, -1), low(N, 0);
    vector<char> isBridge(M, 0);
    int timer = 0;
    struct Frame { int u, parent, parentEdge; size_t idx; };
    for (int s = 0; s < N; s++) {
        if (disc[s] != -1) continue;
        vector<Frame> st;
        disc[s] = low[s] = timer++;
        st.push_back({s, -1, -1, 0});
        while (!st.empty()) {
            Frame &fr = st.back();
            int u = fr.u;
            if (fr.idx < adj[u].size()) {
                auto [v, eid] = adj[u][fr.idx++];
                if (eid == fr.parentEdge) continue;
                if (disc[v] != -1) {
                    low[u] = min(low[u], disc[v]);
                } else {
                    disc[v] = low[v] = timer++;
                    st.push_back({v, u, eid, 0});
                }
            } else {
                st.pop_back();
                if (fr.parentEdge != -1) {
                    int p = fr.parent;
                    low[p] = min(low[p], low[u]);
                    if (low[u] > disc[p]) isBridge[fr.parentEdge] = 1;
                }
            }
        }
    }
    // 2-edge-connected components (ignore bridges).
    vector<int> comp(N, -1);
    int C = 0;
    vector<int> stack2;
    for (int s = 0; s < N; s++) {
        if (comp[s] != -1) continue;
        comp[s] = C;
        stack2.push_back(s);
        while (!stack2.empty()) {
            int u = stack2.back(); stack2.pop_back();
            for (auto [v, eid] : adj[u]) {
                if (isBridge[eid] || comp[v] != -1) continue;
                comp[v] = C;
                stack2.push_back(v);
            }
        }
        C++;
    }
    vector<ll> compSize(C, 0);
    for (int i = 0; i < N; i++) compSize[comp[i]]++;
    vector<ll> compAns(C, 0);
    struct BEdge { ll w; int a, b; };
    vector<BEdge> be;
    for (int i = 0; i < M; i++) if (isBridge[i]) be.push_back({T[i], comp[U[i]], comp[V[i]]});
    if (!be.empty()) {
        sort(be.begin(), be.end(), [](const BEdge& x, const BEdge& y){ return x.w < y.w; });
        ll Wmax = be.back().w;
        // DSU + reconstruction tree.
        vector<int> dsu(C), reconRoot(C);
        vector<ll> cnt(C), formW(C, 0);
        for (int i = 0; i < C; i++) { dsu[i] = i; reconRoot[i] = i; cnt[i] = compSize[i]; }
        function<int(int)> find = [&](int x) { return dsu[x] == x ? x : dsu[x] = find(dsu[x]); };
        vector<array<int,2>> child(2 * C, {-1, -1});
        vector<array<ll,2>> add(2 * C, {0, 0});
        int reconCnt = C;
        for (auto &e : be) {
            int ra = find(e.a), rb = find(e.b);
            if (ra == rb) continue;
            int id = reconCnt++;
            child[id] = {reconRoot[ra], reconRoot[rb]};
            add[id] = {cnt[ra] * (e.w - formW[ra]), cnt[rb] * (e.w - formW[rb])};
            dsu[rb] = ra;
            reconRoot[ra] = id;
            cnt[ra] += cnt[rb];
            formW[ra] = e.w;
        }
        int root = reconRoot[find(0)];
        // Accumulate G from the reconstruction root to the leaves.
        vector<ll> G(C, 0);
        vector<pair<int,ll>> st3;
        st3.push_back({root, 0});
        while (!st3.empty()) {
            auto [node, acc] = st3.back(); st3.pop_back();
            if (node < C) { G[node] = acc; continue; }
            st3.push_back({child[node][0], acc + add[node][0]});
            st3.push_back({child[node][1], acc + add[node][1]});
        }
        for (int c = 0; c < C; c++) compAns[c] = (ll)N * Wmax - G[c];
    }
    vector<ll> ans(N);
    for (int i = 0; i < N; i++) ans[i] = compAns[comp[i]];
    return ans;
}

#ifdef LOCAL_TEST
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<int> U(M), V(M);
    vector<ll> T(M);
    for (int i = 0; i < M; i++) cin >> U[i] >> V[i] >> T[i];
    auto ans = adventure(N, M, U, V, T);
    for (int i = 0; i < N; i++) cout << ans[i] << "\n";
    return 0;
}
#endif
