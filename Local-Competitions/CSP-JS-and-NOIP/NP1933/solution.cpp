#include <bits/stdc++.h>
using namespace std;

static vector<int> bfs(int n, const vector<vector<int>>& adj, int src) {
    vector<int> d(n, -1);
    queue<int> q;
    d[src] = 0;
    q.push(src);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int w : adj[u]) if (d[w] < 0) {
            d[w] = d[u] + 1;
            q.push(w);
        }
    }
    return d;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("road.in", "r", stdin)) return 0;
    if (!freopen("road.out", "w", stdout)) return 0;
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<vector<int>> adj(n);
    for (int i = 0; i < m; i++) {
        int x, y;
        cin >> x >> y;
        --x; --y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    int s1, t1, s2, t2;
    cin >> s1 >> t1 >> s2 >> t2;
    --s1; --s2;
    vector<int> d1 = bfs(n, adj, 0);
    if (d1[s1] < 0 || d1[s1] > t1 || d1[s2] < 0 || d1[s2] > t2) {
        cout << -1 << "\n";
        return 0;
    }
    vector<int> dA = bfs(n, adj, s1);
    vector<int> dB = bfs(n, adj, s2);
    int best = INT_MAX;
    for (int v = 0; v < n; v++) {
        if (d1[v] < 0 || dA[v] < 0 || dB[v] < 0) continue;
        if (d1[v] + dA[v] <= t1 && d1[v] + dB[v] <= t2)
            best = min(best, d1[v] + dA[v] + dB[v]);
    }
    cout << (m - best) << "\n";
    return 0;
}
