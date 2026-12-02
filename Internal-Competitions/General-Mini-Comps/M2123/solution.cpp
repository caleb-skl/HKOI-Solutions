// M2123 Pui Pui (variant B: hunger level mechanics)
//
// Pui Pui travels stations 1..N without going back. The hunger level
// starts at M at station 1. Travelling from station i to i+1 takes H
// seconds, where H is the hunger level at station i after any eating
// there; on arrival the hunger rises by 1, capped at M. At station
// i < N, Pui Pui may rest once (T seconds) and eat any number of the
// C_i carrots available there; each carrot lowers the hunger by 1
// (floor 0) and eating itself takes 0 seconds. Minimise the total
// time to reach station N.
//
// DP over stations: f[h] = minimum time to be at the current station
// with hunger h (before eating there). From hunger h at station i:
//   - no rest: depart with hunger h, arrive with min(h + 1, M),
//     added cost h;
//   - rest and eat e carrots (1 <= e <= min(C_i, h)): depart with
//     hunger h - e, arrive with min(h - e + 1, M), added cost
//     T + (h - e).
// Eating the maximum e = min(C_i, h) always dominates eating less:
// the immediate added cost T + (h - e) decreases as e grows, and a
// lower hunger is never worse for the future, because the remaining
// cost-to-go is non-decreasing in the current hunger (the dynamics
// are monotone: from a lower hunger, mimicking any strategy available
// from a higher hunger keeps every later hunger level <= and hence
// every later leg cost <=). So each state has O(1) transitions and
// the whole DP is O(N * M) time, O(M) memory, int64 throughout.
// (Verified against an exhaustive-e DP and an independent Dijkstra
// shortest-path model on thousands of random small cases.)
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll INF = (ll)4e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    ll T;
    if (!(cin >> N >> M >> T)) return 0;
    vector<ll> C(N + 1, 0);  // 1-indexed; C[N] unused
    for (int i = 1; i <= N - 1; ++i) cin >> C[i];

    vector<ll> f(M + 1, INF), g(M + 1, INF);
    f[M] = 0;  // at station 1 with hunger M
    for (int i = 1; i <= N - 1; ++i) {
        fill(g.begin(), g.end(), INF);
        ll Ci = C[i];
        for (int h = 0; h <= M; ++h) {
            if (f[h] == INF) continue;
            // (a) No rest: depart with hunger h.
            int arr = min(h + 1, M);
            g[arr] = min(g[arr], f[h] + h);
            // (b) Rest and eat the maximum number of carrots.
            ll e = min(Ci, (ll)h);
            if (e >= 1) {
                ll dep = h - e;  // departure hunger after eating
                int arr2 = (int)min(dep + 1, (ll)M);
                g[arr2] = min(g[arr2], f[h] + T + dep);
            }
        }
        f.swap(g);
    }
    ll ans = INF;
    for (int h = 0; h <= M; ++h) ans = min(ans, f[h]);
    cout << ans << "\n";
    return 0;
}
