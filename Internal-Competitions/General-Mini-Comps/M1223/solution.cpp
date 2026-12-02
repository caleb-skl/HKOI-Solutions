// M1223 Lucky Path
// Shortest walk from 0 to N-1 using exactly K edges (vertices and
// edges may repeat; roads are bidirectional).  Input order on the
// first line is N, K, M.
// DP over the number of edges used: dist[v] = shortest walk from 0
// to v with exactly the current number of edges; relax all roads
// K times.  K <= 2000 and M <= 30000, so this is at most
// 2000 * 2 * 30000 = 1.2e8 relaxations.  Output dist[N-1] after
// exactly K steps, or -1 if unreachable.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K, M;
    if (!(cin >> N >> K >> M)) return 0;
    struct Edge { int x, y, w; };
    vector<Edge> edges;
    edges.reserve(M);
    for (int i = 0; i < M; i++) {
        int x, y, w;
        cin >> x >> y >> w;
        edges.push_back({x, y, w});
    }
    const long long INF = (long long)4e14;
    vector<long long> dist(N, INF), ndist(N, INF);
    dist[0] = 0;
    for (int step = 0; step < K; step++) {
        fill(ndist.begin(), ndist.end(), INF);
        for (auto& e : edges) {
            if (dist[e.x] != INF) ndist[e.y] = min(ndist[e.y], dist[e.x] + e.w);
            if (dist[e.y] != INF) ndist[e.x] = min(ndist[e.x], dist[e.y] + e.w);
        }
        dist.swap(ndist);
    }
    cout << (dist[N - 1] == INF ? -1 : dist[N - 1]) << "\n";
    return 0;
}
