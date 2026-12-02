#include <bits/stdc++.h>
using namespace std;

// NP1422: a vertex may appear on the path only if every one
// of its outgoing edges leads to a vertex that can reach t.
// Compute R = set of vertices that can reach t (reverse BFS
// from t), call v good if v is in R and all its out-neighbours
// are in R, then BFS from s over good vertices only.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("road.in", "r", stdin)) return 0;
    if (!freopen("road.out", "w", stdout)) return 0;
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<vector<int>> out(n + 1), rev(n + 1);
    for (int i = 0; i < m; i++) {
        int x, y;
        cin >> x >> y;
        out[x].push_back(y);
        rev[y].push_back(x);
    }
    int s, t;
    cin >> s >> t;
    vector<char> reach(n + 1, 0);
    queue<int> q;
    reach[t] = 1;
    q.push(t);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : rev[u]) if (!reach[v]) { reach[v] = 1; q.push(v); }
    }
    vector<char> good(n + 1, 0);
    for (int v = 1; v <= n; v++) {
        if (!reach[v]) continue;
        bool ok = true;
        for (int to : out[v]) if (!reach[to]) { ok = false; break; }
        good[v] = ok;
    }
    const int INF = 1e9;
    vector<int> dist(n + 1, INF);
    if (good[s]) {
        queue<int> qq;
        dist[s] = 0;
        qq.push(s);
        while (!qq.empty()) {
            int u = qq.front(); qq.pop();
            for (int v : out[u]) {
                if (good[v] && dist[v] == INF) {
                    dist[v] = dist[u] + 1;
                    qq.push(v);
                }
            }
        }
    }
    cout << (dist[t] == INF ? -1 : dist[t]) << "\n";
    return 0;
}
