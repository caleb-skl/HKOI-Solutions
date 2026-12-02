#include <bits/stdc++.h>
using namespace std;

// NP1412: pairs at distance exactly 2 in a tree are exactly
// the pairs of distinct neighbours of a common vertex v.
// For each v, with neighbour weights w_1..w_d: the ordered
// pairs through v contribute (sum w)^2 - sum w^2 to the
// total, and the largest single product through v is the
// product of the two largest neighbour weights. Sum the
// contributions modulo 10007 (computed modularly per vertex
// to avoid overflow); the maximum is a plain 64-bit value.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("link.in", "r", stdin)) return 0;
    if (!freopen("link.out", "w", stdout)) return 0;
    int n;
    if (!(cin >> n)) return 0;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<long long> W(n + 1);
    for (int i = 1; i <= n; i++) cin >> W[i];
    const long long MOD = 10007;
    long long best = 0;
    long long total = 0;
    for (int v = 1; v <= n; v++) {
        long long sumMod = 0, sqMod = 0;
        long long top1 = 0, top2 = 0;
        for (int to : adj[v]) {
            long long w = W[to];
            sumMod = (sumMod + w) % MOD;
            sqMod = (sqMod + w % MOD * (w % MOD)) % MOD;
            if (w > top1) { top2 = top1; top1 = w; }
            else if (w > top2) { top2 = w; }
        }
        if (adj[v].size() >= 2) best = max(best, top1 * top2);
        long long contrib = (sumMod * sumMod - sqMod) % MOD;
        if (contrib < 0) contrib += MOD;
        total += contrib;
        if (total >= (1LL << 60)) total %= MOD;
    }
    cout << best << ' ' << total % MOD << "\n";
    return 0;
}
