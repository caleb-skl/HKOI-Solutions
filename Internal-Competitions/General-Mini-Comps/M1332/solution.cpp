// M1332 Just Sum It
// Given P_d copies of each digit d = 1..9, sum the values of all
// distinct numbers that can be formed using at most P_d copies of
// digit d (any non-empty length), modulo 1,000,000,007.
//
// For a fixed length L and count vector c (sum c_d = L, c_d <= P_d)
// there are L! / prod c_d! distinct strings.  A knapsack DP over
// digits maintains, for each length k:
//   dp[k] = number of distinct strings (sum of k! / prod c_d!),
//   w[k]  = sum over those strings of their digit sums.
// Extending by c copies of digit d interleaves them into each old
// string in C(k + c, c) ways, so both quantities scale by
// C(k + c, c), and w additionally gains d * c per new string.
// By symmetry between positions, the sum of the values of all
// length-L strings is repunit(L) * w[L] / L (each of the L
// positions carries an equal share of the total digit sum); the
// division is a modular inverse, valid since L <= 81 < MOD.
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;

long long modpow(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<int> P(10);
    int T = 0;
    for (int d = 1; d <= 9; d++) {
        if (!(cin >> P[d])) return 0;
        T += P[d];
    }
    vector<vector<long long>> C(T + 1, vector<long long>(T + 1, 0));
    for (int n = 0; n <= T; n++) {
        C[n][0] = C[n][n] = 1;
        for (int k = 1; k < n; k++) {
            C[n][k] = (C[n - 1][k - 1] + C[n - 1][k]) % MOD;
        }
    }
    vector<long long> repunit(T + 1, 0);
    for (int L = 1; L <= T; L++) repunit[L] = (repunit[L - 1] * 10 + 1) % MOD;
    vector<long long> dp(T + 1, 0), w(T + 1, 0);
    dp[0] = 1;
    int curMax = 0;
    for (int d = 1; d <= 9; d++) {
        vector<long long> ndp(T + 1, 0), nw(T + 1, 0);
        for (int k = 0; k <= curMax; k++) if (dp[k]) {
            for (int c = 0; c <= P[d] && k + c <= T; c++) {
                long long ways = C[k + c][c];
                ndp[k + c] = (ndp[k + c] + dp[k] * ways) % MOD;
                long long gain = (w[k] + (long long)d * c % MOD * dp[k]) % MOD;
                nw[k + c] = (nw[k + c] + gain * ways) % MOD;
            }
        }
        curMax += P[d];
        dp.swap(ndp);
        w.swap(nw);
    }
    long long ans = 0;
    for (int L = 1; L <= T; L++) {
        long long term = repunit[L] * w[L] % MOD * modpow(L, MOD - 2) % MOD;
        ans = (ans + term) % MOD;
    }
    cout << ans << "\n";
    return 0;
}
