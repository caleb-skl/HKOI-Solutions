// M1124 Unlock the Treasure
// Visit the K chests in the given order from the start, moving to
// any of the 8 neighbouring cells: orthogonal steps cost 1,
// diagonal steps cost sqrt(2), '#' cells are blocked.  Diagonal
// steps may cut the corner of a '#' cell (the sample's optimum
// uses such diagonals past the '#' at (2,2); forbidding them gives
// 12.41 instead of 10.66).  One Dijkstra run per leg on the
// at-most-100x100 grid; print the total rounded to 2 decimal
// places.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, K;
    if (!(cin >> N >> M >> K)) return 0;
    vector<string> g(N);
    for (int i = 0; i < N; i++) cin >> g[i];
    vector<pair<int, int>> pts;
    int x0, y0;
    cin >> x0 >> y0;
    pts.push_back({x0 - 1, y0 - 1});
    for (int i = 0; i < K; i++) {
        int x, y;
        cin >> x >> y;
        pts.push_back({x - 1, y - 1});
    }
    const double SQ2 = sqrt(2.0);
    const double INF = 1e100;
    auto dijkstra = [&](pair<int, int> src, pair<int, int> dst) {
        vector<vector<double>> dist(N, vector<double>(M, INF));
        using Node = tuple<double, int, int>;
        priority_queue<Node, vector<Node>, greater<Node>> pq;
        dist[src.first][src.second] = 0;
        pq.push({0, src.first, src.second});
        while (!pq.empty()) {
            auto [d, r, c] = pq.top(); pq.pop();
            if (d > dist[r][c] + 1e-12) continue;
            if (r == dst.first && c == dst.second) return d;
            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    if (dr == 0 && dc == 0) continue;
                    int nr = r + dr, nc = c + dc;
                    if (nr < 0 || nr >= N || nc < 0 || nc >= M) continue;
                    if (g[nr][nc] == '#') continue;
                    double nd = d + ((dr != 0 && dc != 0) ? SQ2 : 1.0);
                    if (nd < dist[nr][nc] - 1e-12) {
                        dist[nr][nc] = nd;
                        pq.push({nd, nr, nc});
                    }
                }
            }
        }
        return dist[dst.first][dst.second];
    };
    double total = 0;
    for (size_t i = 1; i < pts.size(); i++) total += dijkstra(pts[i - 1], pts[i]);
    cout.setf(ios::fixed);
    cout << setprecision(2) << total + 1e-9 << "\n";
    return 0;
}
