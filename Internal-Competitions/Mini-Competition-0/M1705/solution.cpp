// M1705 Slippery Stage
// The walk's cost is S(start) plus, for each leg, the
// cheapest path cost counting entered cells (the leg's
// start excluded, its end included) -- junction cells are
// counted once, as the samples confirm.  Legs are
// independent, so run Dijkstra from every distinct leg
// start (at most N*M of them) with move cost = S(entered
// cell), then sum the leg distances.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, K;
    if (!(cin >> N >> M >> K)) return 0;
    vector<vector<int>> S(N, vector<int>(M));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++) cin >> S[i][j];
    vector<pair<int, int>> pts(K + 1);
    for (int i = 0; i <= K; i++) {
        cin >> pts[i].first >> pts[i].second;
        --pts[i].first; --pts[i].second;
    }
    int V = N * M;
    auto id = [&](int r, int c) { return r * M + c; };
    // distinct leg starts
    vector<int> startId(V, -1);
    vector<pair<int, int>> starts;
    for (int i = 0; i < K; i++) {
        int s = id(pts[i].first, pts[i].second);
        if (startId[s] < 0) {
            startId[s] = (int)starts.size();
            starts.push_back(pts[i]);
        }
    }
    const int INF = 1e9;
    vector<vector<int>> dist(starts.size(), vector<int>(V, INF));
    vector<int> d(V);
    vector<char> done(V);
    const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    for (size_t si = 0; si < starts.size(); si++) {
        fill(d.begin(), d.end(), INF);
        auto [sr, sc] = starts[si];
        using Node = pair<int, int>;
        priority_queue<Node, vector<Node>, greater<Node>> pq;
        d[id(sr, sc)] = 0;
        pq.push({0, id(sr, sc)});
        while (!pq.empty()) {
            auto [du, u] = pq.top(); pq.pop();
            if (du != d[u]) continue;
            int r = u / M, c = u % M;
            for (int k = 0; k < 4; k++) {
                int nr = r + dr[k], nc = c + dc[k];
                if (nr < 0 || nr >= N || nc < 0 || nc >= M) continue;
                int v = id(nr, nc);
                int nd = du + S[nr][nc];
                if (nd < d[v]) { d[v] = nd; pq.push({nd, v}); }
            }
        }
        dist[si] = d;
    }
    long long total = S[pts[0].first][pts[0].second];
    for (int i = 0; i < K; i++) {
        int s = startId[id(pts[i].first, pts[i].second)];
        total += dist[s][id(pts[i + 1].first, pts[i + 1].second)];
    }
    cout << total << "\n";
    return 0;
}
