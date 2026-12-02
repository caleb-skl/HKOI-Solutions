#include <bits/stdc++.h>
using namespace std;

// NP1313: the maximum bottleneck between two vertices is
// attained on a maximum spanning tree (any x-y path's
// bottleneck is at most the tree path's). Build a maximum
// spanning forest with Kruskal, then answer each query by
// binary lifting that tracks the minimum edge on the path
// to the LCA; different trees mean -1. (The judge page
// specifies standard I/O for this task.) A query with
// x == y never occurs in the data; it would print the
// initial sentinel 1000000000.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    struct E { int u, v, z; };
    vector<E> edges(m);
    for (int i = 0; i < m; i++) cin >> edges[i].u >> edges[i].v >> edges[i].z;
    sort(edges.begin(), edges.end(), [](const E& a, const E& b) { return a.z > b.z; });
    vector<int> dsu(n + 1);
    iota(dsu.begin(), dsu.end(), 0);
    function<int(int)> find = [&](int x) { return dsu[x] == x ? x : dsu[x] = find(dsu[x]); };
    vector<vector<pair<int, int>>> adj(n + 1);
    for (auto& e : edges) {
        int ru = find(e.u), rv = find(e.v);
        if (ru != rv) {
            dsu[ru] = rv;
            adj[e.u].push_back({e.v, e.z});
            adj[e.v].push_back({e.u, e.z});
        }
    }
    const int LOG = 15;
    vector<array<int, 15>> up(n + 1);
    vector<array<int, 15>> mn(n + 1);
    vector<int> depth(n + 1, -1);
    const int INF = 1000000000;
    for (int root = 1; root <= n; root++) {
        if (depth[root] >= 0) continue;
        depth[root] = 0;
        up[root].fill(0);
        mn[root].fill(INF);
        // iterative DFS
        vector<pair<int, int>> stack2 = {{root, INF}};
        vector<int> parent(n + 1, -1);
        parent[root] = 0;
        while (!stack2.empty()) {
            auto [u, pw] = stack2.back(); stack2.pop_back();
            up[u][0] = parent[u];
            mn[u][0] = pw;
            for (auto [to, w] : adj[u]) {
                if (to == parent[u]) continue;
                if (depth[to] >= 0) continue;
                depth[to] = depth[u] + 1;
                parent[to] = u;
                stack2.push_back({to, w});
            }
        }
    }
    for (int k = 1; k < LOG; k++) {
        for (int v = 1; v <= n; v++) {
            int mid = up[v][k - 1];
            up[v][k] = mid ? up[mid][k - 1] : 0;
            mn[v][k] = mid ? min(mn[v][k - 1], mn[mid][k - 1]) : INF;
        }
    }
    vector<int> comp(n + 1);
    for (int v = 1; v <= n; v++) comp[v] = find(v);
    auto query = [&](int x, int y) {
        if (comp[x] != comp[y]) return -1;
        int ans = INF;
        if (depth[x] < depth[y]) swap(x, y);
        int d = depth[x] - depth[y];
        for (int k = 0; k < LOG; k++) if (d >> k & 1) {
            ans = min(ans, mn[x][k]);
            x = up[x][k];
        }
        if (x == y) return ans;
        for (int k = LOG - 1; k >= 0; k--) {
            if (up[x][k] != up[y][k]) {
                ans = min(ans, mn[x][k]);
                ans = min(ans, mn[y][k]);
                x = up[x][k];
                y = up[y][k];
            }
        }
        ans = min(ans, mn[x][0]);
        ans = min(ans, mn[y][0]);
        return ans;
    };
    int q;
    cin >> q;
    for (int i = 0; i < q; i++) {
        int x, y;
        cin >> x >> y;
        cout << query(x, y) << "\n";
    }
    return 0;
}
