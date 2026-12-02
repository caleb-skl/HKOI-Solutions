// NP1921 - Emiya's Meal Today
// Count non-empty plans (at most one dish per cooking method/row,
// weighted by the product of a[i][j]) in which no ingredient is the
// main ingredient of more than half of the dishes.
//
// Answer = total - sum_j invalid_j, where total counts all
// non-empty plans and invalid_j counts plans where ingredient j is
// the main ingredient of strictly more than half of the dishes.
// Two different ingredients cannot both exceed half, so the
// invalid_j sets are disjoint. For fixed j, a DP over rows tracks
// d = (#dishes with ingredient j) - (#dishes with other
// ingredients); row i contributes a factor 1 (skip), a[i][j]
// (take j, d += 1) or rowsum_i - a[i][j] (take other, d -= 1).
// invalid_j = sum_{d >= 1} dp[d]. O(m n^2) time.
#include <bits/stdc++.h>
using namespace std;
const int MOD = 998244353;

int addmod(int a, int b) { int s = a + b; return s >= MOD ? s - MOD : s; }
int mulmod(long long a, long long b) { return int(a * b % MOD); }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<vector<int>> a(n, vector<int>(m));
    vector<int> rowsum(n, 0);
    for (int i = 0; i < n; i++) {
        long long s = 0;
        for (int j = 0; j < m; j++) {
            cin >> a[i][j];
            s += a[i][j];
        }
        rowsum[i] = int(s % MOD);
    }
    long long total = 1;
    for (int i = 0; i < n; i++) total = total * (1 + rowsum[i]) % MOD;
    total = (total - 1 + MOD) % MOD; // exclude the empty plan

    long long invalid = 0;
    vector<int> dp(2 * n + 1), ndp(2 * n + 1);
    vector<char> colUsed(m, 0);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (a[i][j]) colUsed[j] = 1;
    for (int j = 0; j < m; j++) {
        if (!colUsed[j]) continue;
        fill(dp.begin(), dp.end(), 0);
        dp[n] = 1; // d = 0 at index n
        for (int i = 0; i < n; i++) {
            fill(ndp.begin(), ndp.end(), 0);
            int takeJ = a[i][j];
            int takeOther = addmod(rowsum[i], MOD - takeJ % MOD);
            for (int d = -i; d <= i; d++) {
                int cur = dp[d + n];
                if (!cur) continue;
                ndp[d + n] = addmod(ndp[d + n], cur);                                  // skip row i
                ndp[d + 1 + n] = addmod(ndp[d + 1 + n], mulmod(cur, takeJ));          // dish with j
                ndp[d - 1 + n] = addmod(ndp[d - 1 + n], mulmod(cur, takeOther));      // dish with other
            }
            dp.swap(ndp);
        }
        for (int d = 1; d <= n; d++) invalid += dp[d + n];
    }
    long long ans = (total - invalid % MOD + MOD) % MOD;
    cout << ans << "\n";
    return 0;
}
