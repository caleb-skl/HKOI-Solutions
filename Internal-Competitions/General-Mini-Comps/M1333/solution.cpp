// M1333 Binary Apple Tree
// Root the tree at 1.  Preserve exactly Q branches so that the
// preserved branches form a connected subtree containing the root
// (the statement hints "don't forget to preserve tree's root", and
// the sample forces this reading: the two 20-apple branches are
// both away from the root and cannot both be kept).  Maximise the
// total number of apples on the preserved branches.
//
// Tree knapsack DP: dp[u][k] = maximum apples inside u's subtree
// when k preserved edges are used in u's subtree and u itself is
// kept (so the kept part is connected upward through u).  Children
// are merged one at a time; taking t >= 1 edges from child v's side
// requires also taking the edge (u, v) itself.
#include <bits/stdc++.h>
using namespace std;

int N, Q;
vector<vector<pair<int, int>>> adj;
vector<int> subSize;
vector<vector<int>> dp;

void dfs(int u, int parent) {
    subSize[u] = 0;
    dp[u][0] = 0;
    int used = 0;
    for (auto [v, w] : adj[u]) {
        if (v == parent) continue;
        dfs(v, u);
        vector<int> ndp(N + 1, -1000000000);
        for (int a = 0; a <= used; a++) {
            if (dp[u][a] < -1e8) continue;
            // take nothing from v
            ndp[a] = max(ndp[a], dp[u][a]);
            // take t edges from v's side, plus the edge (u, v) itself
            for (int t = 0; t <= subSize[v] && a + t + 1 <= Q; t++) {
                if (dp[v][t] < -1e8) continue;
                ndp[a + t + 1] = max(ndp[a + t + 1], dp[u][a] + dp[v][t] + w);
            }
        }
        used += subSize[v] + 1;
        dp[u] = ndp;
    }
    subSize[u] = used;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> N >> Q)) return 0;
    adj.assign(N + 1, {});
    for (int i = 0; i < N - 1; i++) {
        int X, Y, Z;
        cin >> X >> Y >> Z;
        adj[X].push_back({Y, Z});
        adj[Y].push_back({X, Z});
    }
    subSize.assign(N + 1, 0);
    dp.assign(N + 1, vector<int>(N + 1, -1000000000));
    dfs(1, 0);
    cout << dp[1][Q] << "\n";
    return 0;
}
