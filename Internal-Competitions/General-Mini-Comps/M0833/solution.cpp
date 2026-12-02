// M0833 Route Planning
// Shortest directed path from S to T; among shortest paths,
// the lexicographically smallest node sequence.  Output
// "length: S ... T", or "No Path" if T is unreachable.
//
// Dijkstra from T on the reversed graph gives dist[v], the
// shortest distance from v to T.  The lexicographically
// smallest shortest path is then built greedily: from the
// current node u, move to the smallest node v with an edge
// u -> v satisfying w(u, v) + dist[v] = dist[u] (such an edge
// starts some shortest path, and lexicographic order is
// decided position by position).  Parallel edges collapse to
// their minimum weight, which is all the test needs.
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const i64 INF = (i64)4e14;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, S, T;
    if (!(cin >> N >> M >> S >> T)) return 0;
    --S; --T;
    vector<tuple<int, int, int>> edges;
    edges.reserve(M);
    vector<vector<pair<int, int>>> radj(N); // reversed, for Dijkstra from T
    for (int i = 0; i < M; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        --u; --v;
        edges.emplace_back(u, v, w);
        radj[v].emplace_back(u, w);
    }
    vector<i64> dist(N, INF);
    dist[T] = 0;
    using pli = pair<i64, int>;
    priority_queue<pli, vector<pli>, greater<pli>> pq;
    pq.emplace(0, T);
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d != dist[u]) continue;
        for (auto [to, w] : radj[u]) {
            if (dist[to] > d + w) {
                dist[to] = d + w;
                pq.emplace(dist[to], to);
            }
        }
    }
    if (dist[S] == INF) {
        cout << "No Path\n";
        return 0;
    }
    // forward adjacency with minimum weight per neighbour, sorted by node
    vector<vector<pair<int, int>>> fadj(N);
    {
        vector<tuple<int, int, int>> es = edges;
        sort(es.begin(), es.end());
        for (auto& [u, v, w] : es) {
            if (!fadj[u].empty() && fadj[u].back().first == v) {
                fadj[u].back().second = min(fadj[u].back().second, w);
            } else {
                fadj[u].emplace_back(v, w);
            }
        }
    }
    vector<int> path;
    path.push_back(S);
    int u = S;
    while (u != T) {
        int nxt = -1;
        for (auto [v, w] : fadj[u]) {
            if (dist[v] != INF && w + dist[v] == dist[u]) { nxt = v; break; }
        }
        if (nxt == -1) break; // cannot happen when dist[S] is finite
        u = nxt;
        path.push_back(u);
    }
    cout << dist[S] << ':';
    for (int node : path) cout << ' ' << node + 1;
    cout << "\n";
    return 0;
}
