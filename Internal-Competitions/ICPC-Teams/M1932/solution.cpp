// M1932 Cactus Path
// Count ordered simple paths (singletons included) in a
// cactus, modulo 1e9+7. Root a DFS tree; every back edge closes
// exactly one cycle, whose vertices form a chain in the tree.
// Process vertices bottom-up maintaining acc[u] = number of
// paths starting at u going into already-processed directions
// (so g[u] = 1 + acc[u] counts paths starting at u downward,
// including [u]). Adding a direction of size d at u creates d
// paths (u, descendant) plus d * acc[u] paths between the new
// direction and earlier ones. A cycle with top v and chain
// c_0 = v, c_1, ..., c_L is folded at v: with h_i = g[c_i]
// (paths starting at c_i outside the cycle), the paths using
// the ring between distinct chain vertices c_i, c_j (i, j >= 1)
// number 2 * sum_{i<j} h_i h_j (two arcs), and the cycle acts
// as one direction of size 2 * sum_{j>=1} h_j at v. Chain edges
// are never added as ordinary child directions.
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<vector<pair<int,int>>> adj(N + 1);
    for (int i = 0; i < M; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back({b, i});
        adj[b].push_back({a, i});
    }
    vector<int> parent(N + 1, 0), parentEdge(N + 1, -1), depth(N + 1, 0), itidx(N + 1, 0);
    vector<char> visited(N + 1, 0), isChainEdge(M, 0);
    vector<vector<vector<int>>> cyclesAt(N + 1);
    vector<int> order;
    order.reserve(N);
    // Iterative DFS from 1 (graph is connected).
    vector<int> st;
    st.push_back(1);
    visited[1] = 1;
    parent[1] = -1;
    while (!st.empty()) {
        int u = st.back();
        if (itidx[u] == 0) order.push_back(u);
        if (itidx[u] < (int)adj[u].size()) {
            auto [to, eid] = adj[u][itidx[u]++];
            if (eid == parentEdge[u]) continue;
            if (!visited[to]) {
                visited[to] = 1;
                parent[to] = u;
                parentEdge[to] = eid;
                depth[to] = depth[u] + 1;
                st.push_back(to);
            } else if (depth[to] < depth[u]) {
                // Back edge u -> to: cycle is the tree chain to..u.
                vector<int> chain;
                chain.push_back(to);
                vector<int> tmp;
                for (int x = u; x != to; x = parent[x]) {
                    tmp.push_back(x);
                    isChainEdge[parentEdge[x]] = 1;
                }
                reverse(tmp.begin(), tmp.end());
                for (int x : tmp) chain.push_back(x);
                cyclesAt[to].push_back(move(chain));
            }
        } else {
            st.pop_back();
        }
    }
    vector<long long> acc(N + 1, 0), g(N + 1, 0);
    long long P2 = 0;
    auto addDirection = [&](int u, long long d) {
        d %= MOD;
        P2 = (P2 + d * acc[u] + d) % MOD;
        acc[u] = (acc[u] + d) % MOD;
    };
    for (int oi = N - 1; oi >= 0; oi--) {
        int u = order[oi];
        for (auto& chain : cyclesAt[u]) {
            int L = (int)chain.size() - 1;
            long long runH = 0, cycInternal = 0, sumH = 0;
            for (int j = 1; j <= L; j++) {
                long long h = (1 + acc[chain[j]]) % MOD;
                cycInternal = (cycInternal + 2 * h % MOD * runH) % MOD;
                runH = (runH + h) % MOD;
                sumH = (sumH + h) % MOD;
            }
            P2 = (P2 + cycInternal) % MOD;
            addDirection(u, 2 * sumH % MOD);
        }
        g[u] = (1 + acc[u]) % MOD;
        int p = parent[u];
        if (p > 0 && !isChainEdge[parentEdge[u]]) addDirection(p, g[u]);
    }
    long long ans = (2 * P2 + N) % MOD;
    cout << ans << "\n";
    return 0;
}
