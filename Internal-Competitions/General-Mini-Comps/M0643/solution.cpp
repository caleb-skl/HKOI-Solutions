// M0643 String Factoring
// Minimum weight of a factoring of S, where a factoring writes
// S as a concatenation of pieces, each either a single
// character or (X)^k for a block X repeated k >= 2 times, X
// itself factored; the weight counts only characters, not
// parentheses or exponents.  Interval DP over substrings:
// f[l][r] = min over split points of f[l][m] + f[m][r], and
// over periods p of the substring (r - l = k * p, k >= 2) of
// f[l][l + p].  |S| <= 380, so O(n^3) is comfortable.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    int n = (int)S.size();
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
    for (int i = 0; i < n; i++) dp[i][i + 1] = 1;
    for (int len = 2; len <= n; len++) {
        for (int l = 0; l + len <= n; l++) {
            int r = l + len;
            int best = INT_MAX;
            for (int m = l + 1; m < r; m++) best = min(best, dp[l][m] + dp[m][r]);
            for (int p = 1; p * 2 <= len; p++) {
                if (len % p != 0) continue;
                bool periodic = true;
                for (int i = l + p; i < r; i++) {
                    if (S[i] != S[i - p]) { periodic = false; break; }
                }
                if (periodic) best = min(best, dp[l][l + p]);
            }
            dp[l][r] = best;
        }
    }
    cout << dp[0][n] << "\n";
    return 0;
}
