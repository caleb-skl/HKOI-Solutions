// M25DJ Spread the News
// Telephone-model broadcast on a tree from root 1: an informed
// person calls one friend per second, and a person informed at
// time t can first call during second t+1. For a node u let dp[u]
// be the time to inform u's subtree once u is informed. If u calls
// its children in some order, the child called j-th is informed at
// time j and finishes at j + dp[child]; calling children in
// decreasing dp order minimises the maximum (a standard exchange
// argument), so dp[u] = max over j of (j + dp[child_j]) with
// children sorted by dp descending. Computed bottom-up.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<vector<int>> adj(N + 1);
    for (int i = 0; i < N - 1; i++) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> parent(N + 1, 0), order;
    order.reserve(N);
    order.push_back(1);
    parent[1] = -1;
    for (size_t i = 0; i < order.size(); i++) {
        int u = order[i];
        for (int v : adj[u]) if (v != parent[u]) {
            parent[v] = u;
            order.push_back(v);
        }
    }
    vector<int> dp(N + 1, 0);
    vector<vector<int>> children(N + 1);
    for (int i = 2; i <= N; i++) children[parent[i]].push_back(i);
    for (int idx = N - 1; idx >= 0; idx--) {
        int u = order[idx];
        auto &ch = children[u];
        if (ch.empty()) { dp[u] = 0; continue; }
        sort(ch.begin(), ch.end(), [&](int a, int b) { return dp[a] > dp[b]; });
        int best = 0;
        for (size_t j = 0; j < ch.size(); j++)
            best = max(best, (int)j + 1 + dp[ch[j]]);
        dp[u] = best;
    }
    cout << dp[1] << "\n";
    return 0;
}
