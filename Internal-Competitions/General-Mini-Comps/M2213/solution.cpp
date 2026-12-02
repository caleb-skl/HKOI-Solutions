// M2213 Twin Cities
//
// Two weighted undirected graphs A and B, each on N vertices. Travel
// inside a graph costs the edge weights; exactly once, teleport from
// any vertex i of A to any vertex j of B at cost |a_i - b_j|. Find the
// minimum time from vertex 1 of A to vertex 1 of B.
//
// The three legs of the trip are independent except for the choice of
// the teleport endpoints, so the answer is
//   min_{i,j} distA[i] + |a_i - b_j| + distB[j],
// where distA is the distance from vertex 1 in A and distB the distance
// to vertex 1 in B (two Dijkstra runs, int64 throughout).
//
// For the cross term, sort B's vertices by b value and precompute
// prefix minima of distB[j] - b_j and suffix minima of distB[j] + b_j.
// For a fixed i, splitting on b_j <= a_i vs b_j >= a_i gives
//   min_j (|a_i - b_j| + distB[j])
//     = min(a_i + pref[k], -a_i + suff[k+1]),
// where k is the last index with b <= a_i (binary search). Each query
// is O(log N), so the total is O((N + M) log N).
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll INF = (ll)4e18;

vector<ll> dijkstra(int N, const vector<vector<pair<int, ll>>>& adj, int src) {
    vector<ll> dist(N + 1, INF);
    dist[src] = 0;
    using pli = pair<ll, int>;
    priority_queue<pli, vector<pli>, greater<pli>> pq;
    pq.push({0, src});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d != dist[u]) continue;
        for (auto [v, w] : adj[u]) {
            if (dist[v] > d + w) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<ll> a(N + 1), b(N + 1);
    for (int i = 1; i <= N; i++) cin >> a[i];
    for (int j = 1; j <= N; j++) cin >> b[j];

    vector<vector<pair<int, ll>>> adjA(N + 1), adjB(N + 1);
    for (int e = 0; e < M; e++) {
        int u, v; ll w;
        cin >> u >> v >> w;
        adjA[u].push_back({v, w});
        adjA[v].push_back({u, w});
    }
    for (int e = 0; e < M; e++) {
        int u, v; ll w;
        cin >> u >> v >> w;
        adjB[u].push_back({v, w});
        adjB[v].push_back({u, w});
    }

    vector<ll> distA = dijkstra(N, adjA, 1);
    vector<ll> distB = dijkstra(N, adjB, 1);

    // B's vertices sorted by b value.
    vector<int> ord(N);
    iota(ord.begin(), ord.end(), 1);
    sort(ord.begin(), ord.end(), [&](int x, int y) { return b[x] < b[y]; });
    vector<ll> bs(N);
    for (int k = 0; k < N; k++) bs[k] = b[ord[k]];
    vector<ll> pref(N), suff(N);
    for (int k = 0; k < N; k++) {
        ll val = distB[ord[k]] - bs[k];
        pref[k] = (k == 0) ? val : min(pref[k - 1], val);
    }
    for (int k = N - 1; k >= 0; k--) {
        ll val = distB[ord[k]] + bs[k];
        suff[k] = (k == N - 1) ? val : min(suff[k + 1], val);
    }

    ll ans = INF;
    for (int i = 1; i <= N; i++) {
        // k = last index with bs[k] <= a[i]; those j contribute
        // a_i + (distB[j] - b_j), the rest (distB[j] + b_j) - a_i.
        int k = int(upper_bound(bs.begin(), bs.end(), a[i]) - bs.begin()) - 1;
        ll best = INF;
        if (k >= 0) best = min(best, a[i] + pref[k]);
        if (k + 1 < N) best = min(best, -a[i] + suff[k + 1]);
        ans = min(ans, distA[i] + best);
    }
    cout << ans << '\n';
    return 0;
}
