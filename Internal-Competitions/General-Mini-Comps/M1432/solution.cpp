// M1432 Dr Jones and ACM
// Count sequences b_1 <= b_2 <= ... <= b_k with values in [1..n] and
// b_i | b_{i+1}, modulo 1e9+7. (Divisibility already forces the
// non-decreasing condition.) DP over the last value:
// dp_{t+1}(v) = sum_{d | v} dp_t(d), computed for all v in O(n log n)
// per step by iterating over multiples; k steps, answer = sum_v dp_k(v).
#include <bits/stdc++.h>
using namespace std;
const int MOD = 1000000007;

int addmod(int a, int b) {
    int s = a + b;
    return s >= MOD ? s - MOD : s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    if (!(cin >> n >> k)) return 0;
    vector<int> dp(n + 1, 1), ndp(n + 1, 0);
    dp[0] = 0;
    for (int t = 1; t < k; t++) {
        fill(ndp.begin(), ndp.end(), 0);
        for (int d = 1; d <= n; d++) {
            if (dp[d] == 0) continue;
            for (int v = d; v <= n; v += d) {
                ndp[v] = addmod(ndp[v], dp[d]);
            }
        }
        dp.swap(ndp);
    }
    long long ans = 0;
    for (int v = 1; v <= n; v++) ans += dp[v];
    cout << ans % MOD << "\n";
    return 0;
}
