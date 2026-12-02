#include <bits/stdc++.h>
using namespace std;

// PC2425: Dijkstra from node 1 over the given edges plus
// teleports x -> y costing K * (x op y). For all three
// operations the teleport cost separates over bits:
// K * (x op y) = sum over bits b of cost_b(x_b, y_b), where
//   AND: cost_b(1, 1) = K 2^b, all other combinations 0
//   OR:  cost_b = K 2^b unless x_b = y_b = 0
//   XOR: cost_b = K 2^b if x_b != y_b, else 0.
// A layered mask graph realises exactly this sum: state
// (m, b) means bits below b of m are already the target's
// bits and bits from b up are still the source's; the two
// transitions at layer b fix bit b to 0 or 1, paying
// cost_b(current bit, chosen bit). Entering at (x, 0)
// from node x and leaving from (y, 17) to node y, the
// unique path for the pair (x, y) costs exactly the
// teleport cost, and every path in the gadget is of this
// form. The graph is implicit: mask edges are generated
// on the fly during Dijkstra.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, S;
    long long K;
    if (!(cin >> N >> M >> S >> K)) return 0;
    vector<vector<pair<int, long long>>> adj(N);
    for (int i = 0; i < M; i++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        --u; --v;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    const int B = 17;
    const int MSK = 1 << B;
    auto cost_b = [&](int xb, int yb, int b) -> long long {
        long long unit = K * (1LL << b);
        if (S == 1) return (xb && yb) ? unit : 0;          // AND
        if (S == 3) return (xb || yb) ? unit : 0;          // OR
        return (xb != yb) ? unit : 0;                      // XOR
    };
    long long total = (long long)N + (long long)(B + 1) * MSK;
    const long long INF = (long long)4e18;
    vector<long long> dist(total, INF);
    auto stateId = [&](int b, int m) -> long long { return (long long)N + (long long)b * MSK + m; };
    using pli = pair<long long, long long>;
    priority_queue<pli, vector<pli>, greater<pli>> pq;
    dist[0] = 0;
    pq.push({0, 0});
    vector<long long> stack;
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d != dist[u]) continue;
        if (u < N) {
            int v = (int)u;
            for (auto [to, w] : adj[v]) {
                if (dist[to] > d + w) { dist[to] = d + w; pq.push({dist[to], to}); }
            }
            long long s0 = stateId(0, v + 1);  // node label = v + 1
            if (dist[s0] > d) { dist[s0] = d; pq.push({d, s0}); }
        } else {
            long long rel = u - N;
            int b = (int)(rel / MSK);
            int m = (int)(rel % MSK);
            if (b < B) {
                int xb = (m >> b) & 1;
                long long s0 = stateId(b + 1, m & ~(1 << b));
                long long c0 = cost_b(xb, 0, b);
                if (dist[s0] > d + c0) { dist[s0] = d + c0; pq.push({dist[s0], s0}); }
                long long s1 = stateId(b + 1, m | (1 << b));
                long long c1 = cost_b(xb, 1, b);
                if (dist[s1] > d + c1) { dist[s1] = d + c1; pq.push({dist[s1], s1}); }
            } else {
                if (m >= 1 && m <= N) {
                    long long node = m - 1;
                    if (dist[node] > d) { dist[node] = d; pq.push({d, node}); }
                }
            }
        }
    }
    for (int v = 2; v <= N; v++) {
        if (v > 2) cout << ' ';
        cout << dist[v - 1];
    }
    cout << "\n";
    return 0;
}
