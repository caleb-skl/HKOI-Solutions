// M0423 Running Course
// Shortest simple cycle in an undirected weighted graph
// (N <= 200).  For each source s, run Dijkstra and take its
// shortest-path tree.  For every edge (u, v, w) with u, v
// different from s whose tree paths from s meet only at s
// (equivalently LCA(u, v) = s in the rooted tree),
// dist[u] + w + dist[v] is a simple cycle through s, and the
// shortest cycle through s is attained by one of these
// candidates.  The answer is the minimum over all s.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    struct Edge { int to, w, id; };
    vector<vector<Edge>> adj(N + 1);
    vector<tuple<int, int, int>> edges;
    for (int i = 0; i < M; i++) {
        int A, B, L;
        cin >> A >> B >> L;
        adj[A].push_back({B, L, i});
        adj[B].push_back({A, L, i});
        edges.push_back({A, B, L});
    }
    const int INF = 1e9;
    int answer = INF;
    vector<int> dist(N + 1), parent(N + 1), depth(N + 1);
    auto lca = [&](int a, int b) {
        while (depth[a] > depth[b]) a = parent[a];
        while (depth[b] > depth[a]) b = parent[b];
        while (a != b) { a = parent[a]; b = parent[b]; }
        return a;
    };
    for (int s = 1; s <= N; s++) {
        fill(dist.begin(), dist.end(), INF);
        fill(parent.begin(), parent.end(), -1);
        fill(depth.begin(), depth.end(), 0);
        dist[s] = 0;
        using P = pair<int, int>;
        priority_queue<P, vector<P>, greater<P>> pq;
        pq.push({0, s});
        vector<char> done(N + 1, 0);
        while (!pq.empty()) {
            auto [d, v] = pq.top(); pq.pop();
            if (done[v]) continue;
            done[v] = 1;
            for (auto e : adj[v]) {
                if (dist[v] + e.w < dist[e.to]) {
                    dist[e.to] = dist[v] + e.w;
                    parent[e.to] = v;
                    depth[e.to] = depth[v] + 1;
                    pq.push({dist[e.to], e.to});
                }
            }
        }
        parent[s] = s;
        for (auto& [u, v, w] : edges) {
            if (u == s || v == s) continue;
            if (dist[u] == INF || dist[v] == INF) continue;
            if (lca(u, v) == s) answer = min(answer, dist[u] + w + dist[v]);
        }
    }
    cout << answer << "\n";
    return 0;
}
