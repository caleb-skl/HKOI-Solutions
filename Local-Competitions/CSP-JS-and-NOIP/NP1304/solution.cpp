#include <bits/stdc++.h>
using namespace std;

// NP1304: for each train, every non-stop station inside its
// interval must have a level strictly below every stop of
// that train, i.e. below the train's minimum stop level.
// Model each train by one auxiliary node tau: edges
// non-stop -> tau (strict, +1) and tau -> stop (non-strict,
// +0). The minimum feasible level of a station is the
// longest path (counting strict edges) ending at it in this
// bipartite graph, which is acyclic for the guaranteed-
// consistent inputs; the answer is the maximum station
// level, i.e. the longest strict chain, which equals the
// minimum possible number of distinct levels.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("level.in", "r", stdin)) return 0;
    if (!freopen("level.out", "w", stdout)) return 0;
    int n, m;
    if (!(cin >> n >> m)) return 0;
    // nodes 1..n stations, n+1..n+m train nodes
    int N = n + m;
    vector<vector<pair<int, int>>> adj(N + 1);  // (to, strict?)
    vector<int> indeg(N + 1, 0);
    vector<char> isStop(n + 1);
    for (int t = 0; t < m; t++) {
        int s;
        cin >> s;
        vector<int> stops(s);
        fill(isStop.begin(), isStop.end(), 0);
        for (int i = 0; i < s; i++) {
            cin >> stops[i];
            isStop[stops[i]] = 1;
        }
        int tau = n + 1 + t;
        int lo = stops.front(), hi = stops.back();
        for (int v = lo; v <= hi; v++) {
            if (!isStop[v]) {
                adj[v].push_back({tau, 1});
                indeg[tau]++;
            }
        }
        for (int u : stops) {
            adj[tau].push_back({u, 0});
            indeg[u]++;
        }
    }
    vector<int> L(N + 1, 0);
    for (int v = 1; v <= n; v++) L[v] = 1;  // stations are at least level 1
    queue<int> q;
    for (int v = 1; v <= N; v++) if (indeg[v] == 0) q.push(v);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (auto [to, strict] : adj[u]) {
            int cand = L[u] + (strict ? 1 : 0);
            // tau nodes carry no base level of their own; the
            // +1 on the strict edge already accounts for it.
            if (cand > L[to]) L[to] = cand;
            if (--indeg[to] == 0) q.push(to);
        }
    }
    int ans = 1;
    for (int v = 1; v <= n; v++) ans = max(ans, L[v]);
    cout << ans << "\n";
    return 0;
}
