// M1713 Biscuit Clicker
// The statement says an upgrade "increases your production rate by
// P_i", but the sample explanation's arithmetic shows the rate is
// MULTIPLIED by P_i (rates 1 -> 5 -> 10 -> 50 for P = 5, 2, 5).
// Model: the bank accumulates at the current rate; each upgrade is
// bought the moment it becomes affordable (the bank hits exactly
// C_i, leaving 0).  For a fixed order the total time is
//   sum_i C_{pi(i)} / rate_{i-1}  +  K / rate_last,
// with rate the product of the bought P's.  N <= 13, so DP over
// subsets: dp[mask] = minimum time to buy exactly the set mask
// (rate[mask] is order-independent); the answer minimises
// dp[mask] + K / rate[mask] over all masks; parent pointers give
// one optimal order.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long K;
    if (!(cin >> N >> K)) return 0;
    vector<long double> C(N), P(N);
    for (int i = 0; i < N; i++) {
        long long c, p;
        cin >> c >> p;
        C[i] = c; P[i] = p;
    }
    int SZ = 1 << N;
    vector<long double> rate(SZ, 1.0L), dp(SZ, 1e300L);
    vector<int> parent(SZ, -1);
    dp[0] = 0;
    for (int mask = 1; mask < SZ; mask++) {
        int b = __builtin_ctz(mask);
        rate[mask] = rate[mask ^ (1 << b)] * P[b];
    }
    for (int mask = 0; mask < SZ; mask++) {
        if (dp[mask] > 1e299L) continue;
        for (int j = 0; j < N; j++) {
            if (mask & (1 << j)) continue;
            int nm = mask | (1 << j);
            long double cand = dp[mask] + C[j] / rate[mask];
            if (cand < dp[nm]) {
                dp[nm] = cand;
                parent[nm] = j;
            }
        }
    }
    long double best = 1e300L;
    int bestMask = 0;
    for (int mask = 0; mask < SZ; mask++) {
        long double total = dp[mask] + (long double)K / rate[mask];
        if (total < best) { best = total; bestMask = mask; }
    }
    vector<int> order;
    for (int mask = bestMask; mask != 0; ) {
        int j = parent[mask];
        order.push_back(j);
        mask ^= (1 << j);
    }
    reverse(order.begin(), order.end());
    cout << order.size() << "\n";
    for (size_t i = 0; i < order.size(); i++) {
        if (i) cout << ' ';
        cout << order[i] + 1;
    }
    if (!order.empty() || true) cout << "\n";
    return 0;
}
