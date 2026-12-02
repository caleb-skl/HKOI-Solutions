// NP1904 - Processing Parts
// Worker a making a stage-L part forces, level by level, every worker
// at walk distance exactly L-1 from a to make a stage-1 part, whose
// neighbours must then supply raw materials. So worker 1 supplies a
// raw material iff there is a walk of length exactly L from a to 1.
// BFS on the parity state graph (v, p) from (1, 0) gives
// dist[v][p] = the shortest walk from 1 to v whose length has parity
// p. A walk of length exactly L from a to 1 exists iff
// dist[a][L mod 2] <= L: any shortest such walk can be padded to
// length L by back-and-forth traversals of one of its edges (+2
// each). (The only walk of length 0 is a = 1 itself; padding it
// needs an incident edge, hence the degree guard below.)
#include <bits/stdc++.h>
using namespace std;

int main() {
    if (!freopen("work.in", "r", stdin)) return 0;
    if (!freopen("work.out", "w", stdout)) return 0;

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    if (!(cin >> n >> m >> q)) return 0;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    const int INF = 1e9;
    vector<array<int, 2>> dist(n + 1, {INF, INF});
    queue<pair<int, int>> qq;
    dist[1][0] = 0;
    qq.emplace(1, 0);
    while (!qq.empty()) {
        auto [v, p] = qq.front(); qq.pop();
        for (int to : adj[v]) {
            if (dist[to][p ^ 1] > dist[v][p] + 1) {
                dist[to][p ^ 1] = dist[v][p] + 1;
                qq.emplace(to, p ^ 1);
            }
        }
    }
    string out;
    for (int i = 0; i < q; i++) {
        int a;
        long long L;
        cin >> a >> L;
        bool yes = dist[a][(size_t)(L & 1LL)] <= L;
        if (yes && a == 1 && L > 0 && dist[1][(size_t)(L & 1LL)] == 0 && adj[1].empty())
            yes = false; // isolated worker 1: no positive-length closed walk
        out += yes ? "Yes\n" : "No\n";
    }
    cout << out;
    return 0;
}
