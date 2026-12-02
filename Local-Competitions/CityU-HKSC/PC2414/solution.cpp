#include <bits/stdc++.h>
using namespace std;

// PC2414: Dijkstra from point 1 over the tunnel edges plus
// teleport edges of cost min(|dx|, |dy|) between every pair
// of points. The complete teleport graph has the same
// shortest paths as the sparse graph containing only the
// X-adjacent and Y-adjacent pairs (each weighted by its
// true teleport cost): for any pair (i, j), if the min is
// attained by |dx|, the chain of X-adjacent points between
// them has teleport costs summing to at most |dx| (each
// hop costs at most its own X gap, and the gaps telescope),
// and symmetrically for |dy|. Zero-weight edges (shared X
// or shared Y) are fine for Dijkstra.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<long long> X(N + 1), Y(N + 1);
    for (int i = 1; i <= N; i++) cin >> X[i] >> Y[i];
    vector<vector<pair<int, long long>>> adj(N + 1);
    auto addEdge = [&](int u, int v, long long w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    };
    for (int j = 0; j < M; j++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        addEdge(u, v, w);
    }
    vector<int> idx(N);
    iota(idx.begin(), idx.end(), 1);
    auto teleportCost = [&](int u, int v) {
        return min(llabs(X[u] - X[v]), llabs(Y[u] - Y[v]));
    };
    sort(idx.begin(), idx.end(), [&](int a, int b) { return X[a] < X[b]; });
    for (int i = 0; i + 1 < N; i++) addEdge(idx[i], idx[i + 1], teleportCost(idx[i], idx[i + 1]));
    sort(idx.begin(), idx.end(), [&](int a, int b) { return Y[a] < Y[b]; });
    for (int i = 0; i + 1 < N; i++) addEdge(idx[i], idx[i + 1], teleportCost(idx[i], idx[i + 1]));
    const long long INF = (long long)4e18;
    vector<long long> dist(N + 1, INF);
    dist[1] = 0;
    using pli = pair<long long, int>;
    priority_queue<pli, vector<pli>, greater<pli>> pq;
    pq.push({0, 1});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d != dist[u]) continue;
        for (auto [to, w] : adj[u]) {
            if (dist[to] > d + w) {
                dist[to] = d + w;
                pq.push({dist[to], to});
            }
        }
    }
    for (int i = 2; i <= N; i++) {
        if (i > 2) cout << ' ';
        cout << dist[i];
    }
    cout << "\n";
    return 0;
}
