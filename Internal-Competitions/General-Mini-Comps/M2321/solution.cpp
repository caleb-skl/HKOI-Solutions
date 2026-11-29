#include <bits/stdc++.h>
using namespace std;

// M2321 Go to School By Bus. Undirected graph on nodes 0..N-1.
// Edge 0 joins U_0,V_0 with unknown integer time T_0 in [1, W];
// edges 1..M-1 have given times. Count the values of T_0 for which
// the number of distinct shortest paths from node 0 to node N-1
// (paths differ by edge sequence), modulo 1,000,000,007, equals K.
//
// Approach: delete edge 0 and run Dijkstra from 0 and from N-1,
// giving distances d0, d1 and shortest-path counts c0, c1. Let
// D = d0[N-1], C = c0[N-1] (the distance / count without edge 0),
// P = d0[U_0] + d1[V_0], Q = d0[V_0] + d1[U_0], p = min(P, Q).
// With T_0 = t, a shortest path using edge 0 has length p + t, and
// the number of such paths is constant in t: cntUse = c0[U_0]*c1[V_0]
// (if P attains p) plus c0[V_0]*c1[U_0] (if Q attains p) — a shortest
// walk never repeats the positive-weight edge 0, so its two halves
// are shortest paths in the graph without edge 0. Hence the total
// number of shortest paths is a step function of t:
//   t < D - p : cntUse        (edge 0 strictly better)
//   t = D - p : C + cntUse    (edge 0 ties the old routes)
//   t > D - p : C             (edge 0 useless)
// (If D is infinite the middle/right regimes vanish; if p is
// infinite edge 0 never helps.) Counting the integers t in [1, W]
// in the matching regimes gives the answer in O(M log N).

const long long MOD = 1000000007LL;
const long long INF = (long long)4e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    long long K, W;
    if (!(cin >> N >> M >> K >> W)) return 0;
    int U0, V0;
    cin >> U0 >> V0;
    vector<vector<pair<int, long long>>> adj(N);
    for (int i = 1; i < M; i++) {
        int u, v;
        long long t;
        cin >> u >> v >> t;
        adj[u].push_back({v, t});
        adj[v].push_back({u, t});
    }

    // Dijkstra distances, then path counts propagated along tight
    // edges in increasing-distance order (parallel edges are separate
    // adjacency entries, so they are counted separately, as required).
    auto solve_side = [&](int src, vector<long long> &dist, vector<long long> &cnt) {
        dist.assign(N, INF);
        cnt.assign(N, 0);
        dist[src] = 0;
        cnt[src] = 1;
        using pli = pair<long long, int>;
        priority_queue<pli, vector<pli>, greater<pli>> pq;
        pq.push({0, src});
        vector<int> order;
        order.reserve(N);
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d != dist[u]) continue;
            order.push_back(u);
            for (auto [v, w] : adj[u]) {
                if (dist[v] > d + w) {
                    dist[v] = d + w;
                    pq.push({dist[v], v});
                }
            }
        }
        for (int u : order) {
            for (auto [v, w] : adj[u]) {
                if (dist[u] + w == dist[v]) {
                    cnt[v] += cnt[u];
                    if (cnt[v] >= MOD) cnt[v] -= MOD;
                }
            }
        }
    };

    vector<long long> d0, c0, d1, c1;
    solve_side(0, d0, c0);
    solve_side(N - 1, d1, c1);

    auto addInf = [&](long long x, long long y) -> long long {
        if (x >= INF / 2 || y >= INF / 2) return INF;
        return x + y;
    };

    long long D = d0[N - 1];
    long long C = (D >= INF / 2) ? 0 : c0[N - 1] % MOD;
    long long P = addInf(d0[U0], d1[V0]);
    long long Q = addInf(d0[V0], d1[U0]);
    long long p = min(P, Q);
    long long cntUse = 0;
    if (P == p && P < INF / 2) cntUse = (cntUse + c0[U0] * c1[V0]) % MOD;
    if (Q == p && Q < INF / 2) cntUse = (cntUse + c0[V0] * c1[U0]) % MOD;

    long long ans = 0;
    if (p >= INF / 2) {
        // Edge 0 can never lie on a 0 -> N-1 route.
        ans = (C == K) ? W : 0;
    } else if (D >= INF / 2) {
        // Every route must use edge 0; its count is the same for all t.
        ans = (cntUse == K) ? W : 0;
    } else {
        long long s = D - p; // threshold: t < s, t = s, t > s
        long long cntA = min(W, s - 1); // t in [1, min(W, s-1)], total cntUse
        if (cntA > 0 && cntUse == K) ans += cntA;
        if (s >= 1 && s <= W && (C + cntUse) % MOD == K) ans += 1; // t = s
        long long lo = max(1LL, s + 1); // t in [max(1, s+1), W], total C
        if (W >= lo && C == K) ans += W - lo + 1;
    }
    cout << ans << "\n";
    return 0;
}
