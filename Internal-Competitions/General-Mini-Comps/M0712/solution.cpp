// M0712 Maximum Sum II
// Maximum-weight assignment on an N x N matrix (N <= 16):
// DP over column subsets -- dp[mask] is the best sum using the
// columns of mask for the first popcount(mask) rows.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<vector<int>> a(N, vector<int>(N));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) cin >> a[i][j];
    int SZ = 1 << N;
    vector<int> dp(SZ, -1);
    dp[0] = 0;
    for (int mask = 0; mask < SZ; mask++) {
        if (dp[mask] < 0) continue;
        int row = __builtin_popcount((unsigned)mask);
        if (row >= N) continue;
        for (int col = 0; col < N; col++) {
            if (mask & (1 << col)) continue;
            int nmask = mask | (1 << col);
            dp[nmask] = max(dp[nmask], dp[mask] + a[row][col]);
        }
    }
    cout << dp[SZ - 1] << "\n";
    return 0;
}
