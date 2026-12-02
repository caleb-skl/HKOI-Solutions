// M223I Independent Set
// Maximum total value of an independent set of at most K
// vertices in a tree (values may be negative; choosing nothing
// gives 0). Root the tree and knapsack-merge the children:
// dp0[s] = best value in the subtree using exactly s chosen
// vertices with the root not chosen, dp1[s] = same with the
// root chosen (so children must use their dp0). Merging is
// capped by subtree sizes, giving O(N * K) overall for
// N, K <= 3000.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    if (!(cin >> N >> K)) return 0;
    vector<long long> A(N + 1);
    for (int i = 1; i <= N; i++) cin >> A[i];
    vector<vector<int>> adj(N + 1);
    for (int i = 0; i < N - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> parent(N + 1, 0), order;
    order.reserve(N);
    vector<int> st = {1};
    parent[1] = -1;
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        order.push_back(u);
        for (int v : adj[u]) if (v != parent[u]) {
            parent[v] = u;
            st.push_back(v);
        }
    }
    const long long NEG = -(1LL << 60);
    vector<vector<long long>> dp0(N + 1), dp1(N + 1);
    vector<int> sz(N + 1, 0);
    for (int oi = N - 1; oi >= 0; oi--) {
        int u = order[oi];
        dp0[u].assign(min(1, K) + 1, NEG);
        dp0[u][0] = 0;
        dp1[u].assign(min(1, K) + 1, NEG);
        if (K >= 1) dp1[u][1] = A[u];
        sz[u] = 1;
        for (int v : adj[u]) if (v != parent[u]) {
            vector<long long> n0(min(sz[u], K) + min(sz[v], K) + 1, NEG), n1(n0.size(), NEG);
            int limU = min(sz[u], K), limV = min(sz[v], K);
            for (int s = 0; s <= limU; s++) {
                if (dp0[u][s] == NEG && dp1[u][s] == NEG) continue;
                for (int t = 0; t <= limV && s + t <= K; t++) {
                    long long childBest = max(dp0[v][t], dp1[v][t]);
                    if (dp0[u][s] != NEG && childBest != NEG)
                        n0[s + t] = max(n0[s + t], dp0[u][s] + childBest);
                    if (dp1[u][s] != NEG && dp0[v][t] != NEG)
                        n1[s + t] = max(n1[s + t], dp1[u][s] + dp0[v][t]);
                }
            }
            // Trim trailing NEG entries beyond the reachable size.
            int reach = min(sz[u] + sz[v], K);
            n0.resize(reach + 1);
            n1.resize(reach + 1);
            dp0[u] = move(n0);
            dp1[u] = move(n1);
            sz[u] += sz[v];
        }
    }
    long long ans = 0;
    for (int s = 0; s <= K && s < (int)dp0[1].size(); s++) {
        ans = max(ans, dp0[1][s]);
        ans = max(ans, dp1[1][s]);
    }
    cout << ans << "\n";
    return 0;
}
