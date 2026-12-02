// M1831 Watching Videos
// Switching to a recommended video and immediately switching
// away costs 0 time (the sample explanation does exactly
// this), so movement along recommendation edges is free; only
// finishing a video costs its length, once. Inside a strongly
// connected component any subset of videos can be finished in
// some order, so each SCC becomes a 0/1 knapsack over its
// videos (time <= H <= 500). The condensation is a DAG; DP over
// it combines knapsacks along paths (max-plus convolution,
// O(H^2) per edge, at most 500 edges).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, H;
    if (!(cin >> N >> H)) return 0;
    vector<int> f(N), l(N);
    for (int i = 0; i < N; i++) cin >> f[i] >> l[i];
    vector<vector<int>> adj(N), radj(N);
    for (int i = 0; i < N; i++) {
        int r;
        cin >> r;
        for (int j = 0; j < r; j++) {
            int to;
            cin >> to;
            --to;
            adj[i].push_back(to);
            radj[to].push_back(i);
        }
    }
    // Kosaraju.
    vector<char> used(N, 0);
    vector<int> order;
    function<void(int)> dfs1 = [&](int u) {
        used[u] = 1;
        for (int to : adj[u]) if (!used[to]) dfs1(to);
        order.push_back(u);
    };
    for (int i = 0; i < N; i++) if (!used[i]) dfs1(i);
    vector<int> comp(N, -1);
    int C = 0;
    function<void(int)> dfs2 = [&](int u) {
        comp[u] = C;
        for (int to : radj[u]) if (comp[to] == -1) dfs2(to);
    };
    for (int i = N - 1; i >= 0; i--) {
        int u = order[i];
        if (comp[u] == -1) { dfs2(u); C++; }
    }
    const long long NEG = -1;
    vector<vector<long long>> knap(C, vector<long long>(H + 1, NEG));
    for (int c = 0; c < C; c++) knap[c][0] = 0;
    for (int v = 0; v < N; v++) {
        int c = comp[v];
        for (int t = H - l[v]; t >= 0; t--) {
            if (knap[c][t] != NEG)
                knap[c][t + l[v]] = max(knap[c][t + l[v]], knap[c][t] + f[v]);
        }
    }
    // Make each knapsack "at most t" (prefix maxima).
    for (int c = 0; c < C; c++)
        for (int t = 1; t <= H; t++) knap[c][t] = max(knap[c][t], knap[c][t - 1]);
    // Condensation DAG edges (deduplicated) and topological order.
    vector<vector<int>> dag(C);
    vector<int> indeg(C, 0);
    vector<vector<char>> seen(C);
    for (int u = 0; u < N; u++) {
        for (int to : adj[u]) {
            int a = comp[u], b = comp[to];
            if (a != b) dag[a].push_back(b);
        }
    }
    for (int c = 0; c < C; c++) {
        sort(dag[c].begin(), dag[c].end());
        dag[c].erase(unique(dag[c].begin(), dag[c].end()), dag[c].end());
        for (int b : dag[c]) indeg[b]++;
    }
    vector<int> topo;
    queue<int> q;
    for (int c = 0; c < C; c++) if (indeg[c] == 0) q.push(c);
    while (!q.empty()) {
        int c = q.front(); q.pop();
        topo.push_back(c);
        for (int b : dag[c]) if (--indeg[b] == 0) q.push(b);
    }
    vector<vector<long long>> dp(C, vector<long long>(H + 1, NEG));
    for (int c = 0; c < C; c++) dp[c] = knap[c];  // start inside c
    vector<long long> ndp(H + 1);
    for (int c : topo) {
        for (int b : dag[c]) {
            fill(ndp.begin(), ndp.end(), NEG);
            for (int t = 0; t <= H; t++) {
                if (dp[c][t] == NEG) continue;
                for (int t2 = 0; t + t2 <= H; t2++) {
                    if (knap[b][t2] == NEG) continue;
                    ndp[t + t2] = max(ndp[t + t2], dp[c][t] + knap[b][t2]);
                }
            }
            for (int t = 0; t <= H; t++) dp[b][t] = max(dp[b][t], ndp[t]);
        }
    }
    long long ans = 0;
    for (int c = 0; c < C; c++)
        for (int t = 0; t <= H; t++) ans = max(ans, dp[c][t]);
    cout << ans << "\n";
    return 0;
}
