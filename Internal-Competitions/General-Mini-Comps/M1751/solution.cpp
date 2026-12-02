// M1751 Normal Permutations
// Count permutations of (1..N) whose longest increasing
// subsequence has length different from 3 and 4, modulo 1e9+7,
// for N <= 60.  answer = #{LIS <= 2} + N! - #{LIS <= 4}.
// By Robinson-Schensted, #{LIS <= k} = sum over partitions
// lambda of N with lambda_1 <= k of (f^lambda)^2, where
// f^lambda = N! / (product of hook lengths).  Partitions with
// parts <= 4 are enumerated by their row-length multiplicities.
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
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> fact(N + 1, 1);
    for (int i = 1; i <= N; i++) fact[i] = fact[i - 1] * i % MOD;
    // countLE[k] = #{LIS <= k} for k = 2, 4
    long long countLE2 = 0, countLE4 = 0;
    // rows: c4 rows of length 4, c3 of length 3, c2 of length 2,
    // c1 of length 1, with 4 c4 + 3 c3 + 2 c2 + c1 = N
    for (int c4 = 0; 4 * c4 <= N; c4++)
        for (int c3 = 0; 4 * c4 + 3 * c3 <= N; c3++)
            for (int c2 = 0; 4 * c4 + 3 * c3 + 2 * c2 <= N; c2++) {
                int c1 = N - 4 * c4 - 3 * c3 - 2 * c2;
                int rows = c1 + c2 + c3 + c4;
                vector<int> lam; // row lengths, descending
                for (int t = 0; t < c4; t++) lam.push_back(4);
                for (int t = 0; t < c3; t++) lam.push_back(3);
                for (int t = 0; t < c2; t++) lam.push_back(2);
                for (int t = 0; t < c1; t++) lam.push_back(1);
                int lam1 = lam.empty() ? 0 : lam[0];
                if (lam1 > 4) continue;
                // conjugate
                vector<int> conj(5, 0);
                for (int col = 1; col <= 4; col++) {
                    int cnt = 0;
                    for (int r = 0; r < rows; r++) if (lam[r] >= col) cnt++;
                    conj[col] = cnt;
                }
                long long hookProd = 1;
                for (int r = 0; r < rows; r++) {
                    for (int col = 1; col <= lam[r]; col++) {
                        int hook = (lam[r] - col) + (conj[col] - (r + 1)) + 1;
                        hookProd = hookProd * hook % MOD;
                    }
                }
                long long f = fact[N] * modpow(hookProd, MOD - 2) % MOD;
                long long f2 = f * f % MOD;
                countLE4 = (countLE4 + f2) % MOD;
                if (lam1 <= 2) countLE2 = (countLE2 + f2) % MOD;
            }
    long long ans = (countLE2 + fact[N] - countLE4) % MOD;
    if (ans < 0) ans += MOD;
    cout << ans << "\n";
    return 0;
}
