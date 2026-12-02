#include <bits/stdc++.h>
using namespace std;

// NP1523: binary search the answer T. All path lengths are
// precomputed once with binary-lifting LCA. For a given T,
// call a path bad if its length exceeds T. Zeroing an edge
// can fix the instance iff some edge lies on EVERY bad path
// (counted with a tree difference array: diff[u]++,
// diff[v]++, diff[lca] -= 2, then subtree sums give, for
// each node, the number of bad paths through the edge to
// its parent) and that edge's travel time is at least
// maxLen - T (so every bad path through it drops to <= T;
// paths avoiding it are already <= T).

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("transport.in", "r", stdin)) return 0;
    if (!freopen("transport.out", "w", stdout)) return 0;
    int n, m;
    if (!(cin >> n >> m)) return 0;
    struct Edge { int to; int w; };
    vector<vector<Edge>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b, t;
        cin >> a >> b >> t;
        adj[a].push_back({b, t});
        adj[b].push_back({a, t});
    }
    vector<int> U(m), V(m);
    for (int i = 0; i < m; i++) cin >> U[i] >> V[i];
    // iterative DFS from root 1: parent, depth, distances, order
    const int LOG = 20;
    vector<array<int, 20>> up(n + 1);
    vector<int> depth(n + 1, 0), pw(n + 1, 0), parent(n + 1, 0);
    vector<long long> distRoot(n + 1, 0);
    vector<int> order;
    order.reserve(n);
    vector<int> st;
    st.push_back(1);
    up[1].fill(0);
    parent[1] = -1;
    vector<int> itidx(n + 1, 0);
    // simple stack-based traversal for parent/depth/order
    vector<int> stack2;
    stack2.push_back(1);
    vector<char> seen(n + 1, 0);
    seen[1] = 1;
    while (!stack2.empty()) {
        int u = stack2.back(); stack2.pop_back();
        order.push_back(u);
        for (auto e : adj[u]) {
            if (!seen[e.to]) {
                seen[e.to] = 1;
                parent[e.to] = u;
                pw[e.to] = e.w;
                depth[e.to] = depth[u] + 1;
                distRoot[e.to] = distRoot[u] + e.w;
                up[e.to][0] = u;
                stack2.push_back(e.to);
            }
        }
    }
    up[1][0] = 0;
    for (int k = 1; k < LOG; k++) {
        for (int v = 1; v <= n; v++) {
            int mid = up[v][k - 1];
            up[v][k] = mid ? up[mid][k - 1] : 0;
        }
    }
    auto lca = [&](int a, int b) {
        if (depth[a] < depth[b]) swap(a, b);
        int d = depth[a] - depth[b];
        for (int k = 0; k < LOG; k++) if (d >> k & 1) a = up[a][k];
        if (a == b) return a;
        for (int k = LOG - 1; k >= 0; k--) {
            if (up[a][k] != up[b][k]) {
                a = up[a][k];
                b = up[b][k];
            }
        }
        return parent[a];
    };
    vector<int> W(m);
    vector<long long> plen(m);
    long long maxLen = 0;
    for (int i = 0; i < m; i++) {
        int w = lca(U[i], V[i]);
        W[i] = w;
        plen[i] = distRoot[U[i]] + distRoot[V[i]] - 2 * distRoot[w];
        maxLen = max(maxLen, plen[i]);
    }
    // nodes in decreasing depth order for subtree accumulation
    vector<int> byDepth = order;
    sort(byDepth.begin(), byDepth.end(), [&](int a, int b) { return depth[a] > depth[b]; });
    vector<int> diff(n + 1);
    auto feasible = [&](long long T) -> bool {
        if (maxLen <= T) return true;
        fill(diff.begin(), diff.end(), 0);
        int bad = 0;
        for (int i = 0; i < m; i++) {
            if (plen[i] > T) {
                bad++;
                diff[U[i]]++;
                diff[V[i]]++;
                diff[W[i]] -= 2;
            }
        }
        long long need = maxLen - T;
        for (int x : byDepth) {
            if (x != 1) {
                if (diff[x] == bad && pw[x] >= need) return true;
                diff[parent[x]] += diff[x];
            }
        }
        return false;
    };
    long long lo = -1, hi = maxLen;
    while (hi - lo > 1) {
        long long mid = lo + (hi - lo) / 2;
        if (feasible(mid)) hi = mid;
        else lo = mid;
    }
    cout << hi << "\n";
    return 0;
}
