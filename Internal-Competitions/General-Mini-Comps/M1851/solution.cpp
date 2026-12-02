// M1851 Driver
// Shortest trail from A to C through B, no edge used twice.  The trail
// splits at B into edge-disjoint paths A->B and B->C; reversing the
// second gives two edge-disjoint paths into B (from A and from C),
// i.e. a 2-unit min-cost flow.  Successive shortest paths: Dijkstra
// from A, then Dijkstra from C in the residual graph where used edges
// reverse with cost -w, using distA as potentials (reduced costs are
// 0 on the reversed path edges and >= 0 elsewhere by the triangle
// inequality).  Sending flow along both directions of one edge would
// cancel and only add cost, so the doubled-arc model is exact.
#include <bits/stdc++.h>
using namespace std;
const long long INF = (long long)4e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, A, B, C;
    if (!(cin >> N >> M >> A >> B >> C)) return 0;
    struct EdgeInfo { int u, v; long long w; };
    vector<EdgeInfo> edges(M);
    vector<vector<pair<int, int>>> adj(N + 1);
    for (int i = 0; i < M; i++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        edges[i] = {u, v, w};
        adj[u].push_back({v, i});
        adj[v].push_back({u, i});
    }
    // Dijkstra from A
    vector<long long> distA(N + 1, INF);
    vector<int> parEdge(N + 1, -1), parNode(N + 1, -1);
    distA[A] = 0;
    using pli = pair<long long, int>;
    priority_queue<pli, vector<pli>, greater<pli>> pq;
    pq.push({0, A});
    while (!pq.empty()) {
        auto [d, x] = pq.top(); pq.pop();
        if (d != distA[x]) continue;
        for (auto [y, ei] : adj[x]) {
            long long nd = d + edges[ei].w;
            if (nd < distA[y]) {
                distA[y] = nd;
                parEdge[y] = ei;
                parNode[y] = x;
                pq.push({nd, y});
            }
        }
    }
    if (distA[B] == INF) {
        cout << "Boring trip\n";
        return 0;
    }
    // used[ei]: +1 if the A->B path traverses u->v, -1 if v->u, else 0
    vector<int> used(M, 0);
    for (int x = B; x != A; ) {
        int ei = parEdge[x];
        int p = parNode[x];
        used[ei] = (edges[ei].u == p && edges[ei].v == x) ? 1 : -1;
        x = p;
    }
    // Dijkstra from C on residual arcs, potentials = distA
    vector<long long> dist(N + 1, INF);
    dist[C] = 0;
    pq.push({0, C});
    while (!pq.empty()) {
        auto [d, x] = pq.top(); pq.pop();
        if (d != dist[x]) continue;
        if (x == B) break;
        for (auto [y, ei] : adj[x]) {
            long long w = edges[ei].w;
            long long cost;
            if (used[ei] == 0) cost = w;
            else if ((used[ei] == 1 && edges[ei].u == x) || (used[ei] == -1 && edges[ei].v == x))
                continue; // forward direction exhausted
            else cost = -w; // reverse of the used direction
            long long rc = cost + distA[x] - distA[y];
            long long nd = d + rc;
            if (nd < dist[y]) {
                dist[y] = nd;
                pq.push({nd, y});
            }
        }
    }
    if (dist[B] == INF) {
        cout << "Boring trip\n";
        return 0;
    }
    long long trueDist2 = dist[B] - distA[C] + distA[B];
    cout << distA[B] + trueDist2 << "\n";
    return 0;
}
