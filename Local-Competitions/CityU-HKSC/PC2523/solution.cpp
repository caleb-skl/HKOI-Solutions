#include <bits/stdc++.h>
using namespace std;

// PC2523: root the tree. dp[v][c][k] = minimum flips in the
// subtree of v when v gets colour c and k says whether v
// already has a child with colour c (k in {0,1}); a vertex
// may have at most one same-coloured neighbour in total,
// so a child with the same colour as v additionally
// requires the child's own same-colour-child count to be
// 0 (the parent uses up the child's slot). Children are
// merged with a two-state knapsack over "same-colour child
// slot used or not".

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> C(N + 1);
    for (int i = 1; i <= N; i++) cin >> C[i];
    vector<vector<int>> adj(N + 1);
    for (int i = 0; i < N - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> parent(N + 1, 0);
    vector<int> order;
    order.reserve(N);
    vector<int> st = {1};
    parent[1] = -1;
    while (!st.empty()) {
        int v = st.back(); st.pop_back();
        order.push_back(v);
        for (int to : adj[v])
            if (to != parent[v]) {
                parent[to] = v;
                st.push_back(to);
            }
    }
    const int INF = 1e9;
    vector<array<array<int, 2>, 2>> dp(N + 1);
    for (int oi = N - 1; oi >= 0; oi--) {
        int v = order[oi];
        for (int c = 0; c < 2; c++) {
            int cur[2] = {0, INF};  // cur[t]: t = same-colour child slot used
            for (int to : adj[v]) {
                if (to == parent[v]) continue;
                int sameCost = dp[to][c][0];                       // child colour c, its slot free for parent
                int diffCost = min(dp[to][1 - c][0], dp[to][1 - c][1]);
                int nxt[2] = {INF, INF};
                for (int t = 0; t < 2; t++) {
                    if (cur[t] >= INF) continue;
                    nxt[t] = min(nxt[t], cur[t] + diffCost);
                    if (t == 0) nxt[1] = min(nxt[1], cur[t] + sameCost);
                }
                cur[0] = nxt[0]; cur[1] = nxt[1];
            }
            int add = (C[v] != c) ? 1 : 0;
            dp[v][c][0] = cur[0] + add;
            dp[v][c][1] = cur[1] + add;
        }
    }
    int ans = INF;
    for (int c = 0; c < 2; c++)
        for (int k = 0; k < 2; k++)
            ans = min(ans, dp[1][c][k]);
    cout << ans << "\n";
    return 0;
}
