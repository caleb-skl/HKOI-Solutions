#include <bits/stdc++.h>
using namespace std;
const long long INFLL = (long long)4e18;

// NP1722: total cost = sum over non-root v of w(parent(v), v)
// * depth(v). Layered subset DP per root r: dp[mask] = min
// cost of digging exactly mask (r in mask) using complete
// layers; one phase adds a whole new layer T (disjoint from
// mask), charging phase * sum_{v in T} minDist(v, mask) — each
// vertex's parent can be taken as its cheapest neighbour in
// the pre-layer set, and charging by layer equals charging by
// depth in the realised tree. n <= 12, so 3^n subset work per
// root and phase is fine.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("treasure.in", "r", stdin)) return 0;
    if (!freopen("treasure.out", "w", stdout)) return 0;
    int n, m;
    if (!(cin >> n >> m)) return 0;
    const long long INFW = (long long)4e12;
    vector<vector<long long>> w(n, vector<long long>(n, INFW));
    for (int i = 0; i < m; i++) {
        int a, b;
        long long v;
        cin >> a >> b >> v;
        --a; --b;
        w[a][b] = w[b][a] = min(w[a][b], v);
    }
    if (n == 1) { cout << 0 << "\n"; return 0; }
    int FULL = (1 << n) - 1;
    long long answer = INFLL;
    vector<long long> dp(1 << n), ndp(1 << n);
    vector<long long> best(n), subSum(1 << n);
    for (int root = 0; root < n; root++) {
        fill(dp.begin(), dp.end(), INFLL);
        dp[1 << root] = 0;
        for (int phase = 1; phase <= n - 1; phase++) {
            ndp = dp;  // add nothing this phase
            for (int mask = 0; mask <= FULL; mask++) {
                if (dp[mask] == INFLL) continue;
                int rest = FULL ^ mask;
                if (!rest) continue;
                for (int v = 0; v < n; v++) {
                    best[v] = INFW;
                    if (rest & (1 << v)) {
                        for (int u = 0; u < n; u++)
                            if (mask & (1 << u)) best[v] = min(best[v], w[u][v]);
                    }
                }
                // enumerate submask T of rest; subSum via lowbit
                subSum[0] = 0;
                for (int sub = 1; sub <= rest; sub++) {
                    if (sub & ~rest) { subSum[sub] = INFW; continue; }
                    int b = __builtin_ctz(sub);
                    int prev = sub ^ (1 << b);
                    subSum[sub] = (subSum[prev] >= INFW / 2 || best[b] >= INFW / 2)
                                      ? INFW : subSum[prev] + best[b];
                }
                for (int sub = rest; sub; sub = (sub - 1) & rest) {
                    if (subSum[sub] >= INFW / 2) continue;
                    long long cand = dp[mask] + (long long)phase * subSum[sub];
                    int nmask = mask | sub;
                    if (cand < ndp[nmask]) ndp[nmask] = cand;
                }
            }
            dp.swap(ndp);
        }
        answer = min(answer, dp[FULL]);
    }
    if (answer >= INFLL / 2) cout << -1 << "\n";  // disconnected (not in tests)
    else cout << answer << "\n";
    return 0;
}
