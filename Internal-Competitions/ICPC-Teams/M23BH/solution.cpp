// M23BH Homogeneous Construction
// Reassign heights H (in [1, 1e9]) and weights W (in [1, 1e9]) so
// that with directed costs cost(u->v) = W + H_v - H_u the
// shortest distances from vertex 1 are exactly the given D.
// For any path, the height terms telescope, so
//   dist(1, v) = H_v - H_1 + (shortest path weight in the
//   undirected W-metric).
// Take T_v = hop distance (BFS depth) from vertex 1 and set
// W_e = max(1, |T_u - T_v|): then the W-distance from 1 to v is
// exactly T_v (tree paths give <=, and every edge has
// W_e >= |T_u - T_v| gives >= by the triangle inequality).
// Setting H_v = D_v + H_1 - T_v with H_1 = 200000 makes
// dist(1, v) = D_v for all v, and all H_v lie in [1, 1.2e6]
// because 0 <= D_v <= 1e6 and T_v <= N - 1 <= 1e5 - 1. Every
// directed cycle has cost sum W_e > 0, so the distances are
// well defined.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<long long> D(N);
    for (int i = 0; i < N; i++) cin >> D[i];
    vector<pair<int,int>> edges(M);
    vector<vector<int>> adj(N);
    for (int i = 0; i < M; i++) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        edges[i] = {u, v};
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> depth(N, -1);
    queue<int> q;
    depth[0] = 0;
    q.push(0);
    while (!q.empty()) {
        int v = q.front(); q.pop();
        for (int to : adj[v]) if (depth[to] == -1) {
            depth[to] = depth[v] + 1;
            q.push(to);
        }
    }
    const long long H1 = 200000;
    for (int i = 0; i < N; i++) {
        long long H = D[i] + H1 - depth[i];
        cout << H << (i + 1 == N ? '\n' : ' ');
    }
    for (auto &e : edges) {
        long long W = max(1, abs(depth[e.first] - depth[e.second]));
        cout << W << "\n";
    }
    return 0;
}
