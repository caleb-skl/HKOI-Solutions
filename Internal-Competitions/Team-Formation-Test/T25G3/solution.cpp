// T25G3 Highway Reversal
// Before the reversal time T only original-direction edges exist; after T
// only reversed edges exist. So an optimal trip travels in the original
// graph to some node v, arriving at d1[v] <= T, waits until T, then follows
// reversed edges from v to C. A reversed walk v -> C is an original walk
// C -> v, so with d2[v] = dist_original(C, v):
//   answer(T) = min( d1[C]            if d1[C] <= T,
//                    T + min{ d2[v] : d1[v] <= T } ).
// Two Dijkstra runs + one offline sweep over queries sorted by T.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = (ll)4e18;

vector<ll> dijkstra(int n, const vector<vector<pair<int, ll>>> &adj, int src) {
    vector<ll> d(n + 1, INF);
    d[src] = 0;
    using pli = pair<ll, int>;
    priority_queue<pli, vector<pli>, greater<pli>> pq;
    pq.emplace(0, src);
    while (!pq.empty()) {
        auto [du, u] = pq.top(); pq.pop();
        if (du != d[u]) continue;
        for (auto [v, w] : adj[u]) {
            if (d[v] > du + w) {
                d[v] = du + w;
                pq.emplace(d[v], v);
            }
        }
    }
    return d;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, Q;
    if (!(cin >> N >> M >> Q)) return 0;
    int R, C;
    cin >> R >> C;
    vector<vector<pair<int, ll>>> adj(N + 1);
    for (int i = 0; i < M; i++) {
        int u, v; ll w;
        cin >> u >> v >> w;
        adj[u].emplace_back(v, w);
    }
    vector<ll> d1 = dijkstra(N, adj, R); // R -> v, original direction
    vector<ll> d2 = dijkstra(N, adj, C); // C -> v, original direction

    vector<int> order(N);
    iota(order.begin(), order.end(), 1);
    sort(order.begin(), order.end(),
         [&](int a, int b) { return d1[a] < d1[b]; });

    vector<ll> T(Q);
    for (int i = 0; i < Q; i++) cin >> T[i];
    vector<int> qo(Q);
    iota(qo.begin(), qo.end(), 0);
    sort(qo.begin(), qo.end(), [&](int a, int b) { return T[a] < T[b]; });

    vector<ll> ans(Q, -1);
    ll best = INF; // min d2[v] over inserted nodes (d1[v] <= current T)
    size_t p = 0;
    for (int qi : qo) {
        ll t = T[qi];
        while (p < order.size() && d1[order[p]] <= t) {
            best = min(best, d2[order[p]]);
            p++;
        }
        ll cur = INF;
        if (d1[C] <= t) cur = d1[C];
        if (best < INF) cur = min(cur, t + best);
        ans[qi] = (cur >= INF ? -1 : cur);
    }
    for (int i = 0; i < Q; i++) cout << ans[i] << '\n';
    return 0;
}
