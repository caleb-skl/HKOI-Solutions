// M2137 Homeland Railway
// The price of a line depends on the company of the previous
// line, so run Dijkstra on states (city, company of the last
// line used), with a dummy company M meaning "no previous
// line" (all its discounts are 0, so the first line costs its
// full price). Traversing a line of company j with price t
// from state (u, i) costs max(t - d[i][j], 0) and leads to
// state (v, j). N * (M + 1) <= 5000 * 51 states; each line is
// relaxed once per state at its tail city.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<int> L(M);
    long long total = 0;
    for (int i = 0; i < M; i++) { cin >> L[i]; total += L[i]; }
    vector<vector<long long>> d(M + 1, vector<long long>(M, 0));
    for (int i = 0; i < M; i++)
        for (int j = 0; j < M; j++) cin >> d[i][j];
    struct Line { int to; int comp; long long t; };
    vector<vector<Line>> adj(N + 1);
    long long idx = 0;
    for (int i = 0; i < M; i++) {
        for (int k = 0; k < L[i]; k++, idx++) {
            int x, y;
            long long t;
            cin >> x >> y >> t;
            adj[x].push_back({y, i, t});
            adj[y].push_back({x, i, t});
        }
    }
    const long long INF = (1LL << 62);
    vector<vector<long long>> dist(N + 1, vector<long long>(M + 1, INF));
    using Node = tuple<long long,int,int>;  // (cost, city, last company)
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    dist[1][M] = 0;
    pq.emplace(0, 1, M);
    while (!pq.empty()) {
        auto [cost, u, i] = pq.top(); pq.pop();
        if (cost != dist[u][i]) continue;
        for (auto& e : adj[u]) {
            long long nc = cost + max(e.t - d[i][e.comp], 0LL);
            if (nc < dist[e.to][e.comp]) {
                dist[e.to][e.comp] = nc;
                pq.emplace(nc, e.to, e.comp);
            }
        }
    }
    long long ans = INF;
    for (int i = 0; i <= M; i++) ans = min(ans, dist[N][i]);
    cout << ans << "\n";
    return 0;
}
