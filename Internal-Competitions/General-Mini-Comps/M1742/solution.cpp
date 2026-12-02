// M1742 Number of Spanning Trees
// In a cactus graph every biconnected component is either a
// single edge (a bridge, present in every spanning tree) or a
// simple cycle of length L (a spanning tree drops exactly one
// of its edges: L choices).  The number of spanning trees is
// the product of the cycle lengths, modulo 998244353.  Cycles
// may share vertices, so they are enumerated directly: in a DFS
// tree every non-tree edge is a back edge closing exactly one
// simple cycle, of length depth[u] - depth[v] + 1.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<vector<pair<int, int>>> adj(N + 1); // (to, edge id)
    for (int i = 0; i < M; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back({v, i});
        adj[v].push_back({u, i});
    }
    const long long MOD = 998244353LL;
    long long ans = 1;
    vector<int> depth(N + 1, -1);
    vector<int> parentEdge(N + 1, -1);
    vector<size_t> itidx(N + 1, 0);
    vector<int> stack;
    for (int s = 1; s <= N; s++) {
        if (depth[s] != -1) continue;
        depth[s] = 0;
        stack.push_back(s);
        while (!stack.empty()) {
            int u = stack.back();
            if (itidx[u] < adj[u].size()) {
                auto [v, eid] = adj[u][itidx[u]++];
                if (eid == parentEdge[u]) continue;
                if (depth[v] == -1) {
                    depth[v] = depth[u] + 1;
                    parentEdge[v] = eid;
                    stack.push_back(v);
                } else if (depth[v] < depth[u]) {
                    // back edge u -> v (ancestor): one simple cycle
                    long long len = (long long)depth[u] - depth[v] + 1;
                    ans = ans * (len % MOD) % MOD;
                }
            } else {
                stack.pop_back();
            }
        }
    }
    cout << ans << "\n";
    return 0;
}
