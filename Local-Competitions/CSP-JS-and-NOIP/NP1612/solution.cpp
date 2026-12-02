#include <bits/stdc++.h>
using namespace std;

// NP1612: root the tree at 1. For player (S, T) with w = lca:
//  - up part (S up to w): the player is at ancestor u of S at
//    time depth[S] - depth[u], so u observes them iff
//    depth[S] = depth[u] + W_u.
//  - down part (w down to T): at descendant u of w at time
//    depth[S] + depth[u] - 2*depth[w], so u observes them iff
//    depth[S] - 2*depth[w] = W_u - depth[u].
// Both counts are offline Euler-tour range queries: players
// are points keyed by depth[S] (for the up part, positioned
// at S and at w) resp. by depth[S] - 2*depth[w] (for the down
// part, positioned at T and at w). For node u:
//   up(u)   = #{S in sub(u), key matches} - #{w in sub(u),
//             key matches} + #{w == u, key matches}
//   down(u) = #{T in sub(u), key matches} - #{w in sub(u),
//             key matches}
// The lca node itself belongs to the up part (the key
// equation there is the same), so the down part has no
// equality term — otherwise a player observed exactly at
// its lca would be counted twice.

static int cntRange(const vector<int> &v, int lo, int hi) {
    auto a = lower_bound(v.begin(), v.end(), lo);
    auto b = upper_bound(v.begin(), v.end(), hi);
    return int(b - a);
}
static int cntEq(const vector<int> &v, int x) {
    auto r = equal_range(v.begin(), v.end(), x);
    return int(r.second - r.first);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("running.in", "r", stdin)) return 0;
    if (!freopen("running.out", "w", stdout)) return 0;
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> W(n + 1);
    for (int j = 1; j <= n; j++) cin >> W[j];
    struct Player { int s, t; };
    vector<Player> pl(m);
    for (int i = 0; i < m; i++) cin >> pl[i].s >> pl[i].t;

    // iterative DFS: parent, depth, tin/tout, order
    const int LOG = 20;
    vector<array<int, 20>> up(n + 1);
    vector<int> depth(n + 1, 0), tin(n + 1, 0), tout(n + 1, 0), parent(n + 1, 0);
    int timer = 0;
    vector<int> stack;
    vector<int> itidx(n + 1, 0);
    stack.push_back(1);
    parent[1] = 1;
    up[1].fill(1);
    vector<int> order;
    // standard iterative DFS with entry/exit events
    vector<pair<int, int>> st;
    st.push_back({1, 0});
    parent[1] = 1;
    while (!st.empty()) {
        auto [u, state] = st.back();
        st.pop_back();
        if (state == 0) {
            tin[u] = ++timer;
            st.push_back({u, 1});
            for (int v : adj[u]) if (v != parent[u]) {
                parent[v] = u;
                depth[v] = depth[u] + 1;
                st.push_back({v, 0});
            }
        } else {
            tout[u] = timer;
        }
    }
    for (int u = 1; u <= n; u++) up[u][0] = parent[u];
    // build binary lifting in depth order
    vector<int> byDepth(n);
    iota(byDepth.begin(), byDepth.end(), 1);
    sort(byDepth.begin(), byDepth.end(), [&](int a, int b) { return depth[a] < depth[b]; });
    for (int u : byDepth) {
        up[u][0] = parent[u];
        for (int j = 1; j < LOG; j++) up[u][j] = up[ up[u][j - 1] ][j - 1];
    }
    auto lca = [&](int a, int b) {
        if (depth[a] < depth[b]) swap(a, b);
        int diff = depth[a] - depth[b];
        for (int j = 0; j < LOG; j++) if (diff >> j & 1) a = up[a][j];
        if (a == b) return a;
        for (int j = LOG - 1; j >= 0; j--)
            if (up[a][j] != up[b][j]) { a = up[a][j]; b = up[b][j]; }
        return parent[a];
    };

    // point lists, keyed by depth[S] (up) and by key = depth[S] - 2*depth[w] + n (down)
    vector<vector<int>> startByDepth(n + 1), lcaByDepth(n + 1);
    vector<vector<int>> endByKey(2 * n + 1), lcaByKey(2 * n + 1);
    for (auto &p : pl) {
        int w = lca(p.s, p.t);
        int dS = depth[p.s];
        startByDepth[dS].push_back(tin[p.s]);
        lcaByDepth[dS].push_back(tin[w]);
        int key = dS - 2 * depth[w] + n;
        endByKey[key].push_back(tin[p.t]);
        lcaByKey[key].push_back(tin[w]);
    }
    for (auto &v : startByDepth) sort(v.begin(), v.end());
    for (auto &v : lcaByDepth) sort(v.begin(), v.end());
    for (auto &v : endByKey) sort(v.begin(), v.end());
    for (auto &v : lcaByKey) sort(v.begin(), v.end());

    vector<long long> ans(n + 1, 0);
    for (int u = 1; u <= n; u++) {
        long long total = 0;
        int K = depth[u] + W[u];
        if (K <= n) {
            total += cntRange(startByDepth[K], tin[u], tout[u]);
            total -= cntRange(lcaByDepth[K], tin[u], tout[u]);
            total += cntEq(lcaByDepth[K], tin[u]);
        }
        int key = W[u] - depth[u] + n;
        if (0 <= key && key <= 2 * n) {
            total += cntRange(endByKey[key], tin[u], tout[u]);
            total -= cntRange(lcaByKey[key], tin[u], tout[u]);
        }
        ans[u] = total;
    }
    string out;
    for (int u = 1; u <= n; u++) {
        out.append(to_string(ans[u]));
        out.push_back(u == n ? '\n' : ' ');
    }
    cout << out;
    return 0;
}
