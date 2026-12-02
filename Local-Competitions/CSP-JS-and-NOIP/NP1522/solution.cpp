#include <bits/stdc++.h>
using namespace std;

// NP1522: count ways to choose k non-overlapping non-empty
// substrings of A whose concatenation is B, modulo 1e9+7.
// Let f[t][i][j] be the number of ways to match the prefix
// B[0..j) using t substrings inside the prefix A[0..i), and
// dp[t][i][j] the same count with the t-th substring ending
// exactly at A[i-1]. Then
//   dp[t][i][j] = [A[i-1] == B[j-1]] *
//                 (dp[t][i-1][j-1] + f[t-1][i-1][j-1])
// (extend the t-th substring by one character, or start it
// as a single character at A[i-1]), and
//   f[t][i][j] = f[t][i-1][j] + dp[t][i][j].
// Only two t-layers are kept. O(k * n * m) time.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("substring.in", "r", stdin)) return 0;
    if (!freopen("substring.out", "w", stdout)) return 0;
    int n, m, K;
    if (!(cin >> n >> m >> K)) return 0;
    string A, B;
    cin >> A >> B;
    const int MOD = 1000000007;
    auto addmod = [&](int a, int b) {
        int s = a + b;
        if (s >= MOD) s -= MOD;
        return s;
    };
    // fPrev[j] for current i: f[t-1][i][j]; we rebuild per t.
    // Full 2D arrays per layer: fPrev[i][j], and dp/f cur.
    vector<vector<int>> fPrev(n + 1, vector<int>(m + 1, 0)), fCur(n + 1, vector<int>(m + 1, 0));
    vector<vector<int>> dpCur(n + 1, vector<int>(m + 1, 0));
    for (int i = 0; i <= n; i++) fPrev[i][0] = 1;  // t = 0: empty B prefix
    for (int t = 1; t <= K; t++) {
        for (int j = 0; j <= m; j++) {
            dpCur[0][j] = 0;
            fCur[0][j] = 0;
        }
        for (int i = 0; i <= n; i++) {
            dpCur[i][0] = 0;
            fCur[i][0] = 0;
        }
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                int v = 0;
                if (A[i - 1] == B[j - 1]) {
                    v = addmod(dpCur[i - 1][j - 1], fPrev[i - 1][j - 1]);
                }
                dpCur[i][j] = v;
                fCur[i][j] = addmod(fCur[i - 1][j], v);
            }
        }
        // j = 0 column for fCur stays 0 for t >= 1; row i = 0 stays 0
        fPrev.swap(fCur);
    }
    cout << fPrev[n][m] % MOD << "\n";
    return 0;
}
