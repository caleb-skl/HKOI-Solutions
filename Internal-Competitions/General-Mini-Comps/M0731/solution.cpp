// M0731 Maximum Product
// Insert exactly K multiplication signs between the digits of
// a number of length L < 35 (digits are non-zero), splitting it
// into K + 1 factors, to maximise the product.  Classic DP:
// dp[i][p] = best product using the first i digits in p
// factors.  Every partial product is a product of chunks whose
// lengths sum to at most 34, so it stays below 10^34 -- far
// inside unsigned __int128 (max ~1.7e38), giving exact results
// with no big-integer library.
#include <bits/stdc++.h>
using namespace std;
using u128 = unsigned __int128;

static string toString(u128 x) {
    if (x == 0) return "0";
    string s;
    while (x > 0) {
        s += char('0' + int(x % 10));
        x /= 10;
    }
    reverse(s.begin(), s.end());
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    int K;
    if (!(cin >> s)) return 0;
    if (!(cin >> K)) return 0;
    int L = (int)s.size();
    // val[i][j] = numeric value of s[i..j)
    vector<vector<u128>> val(L + 1, vector<u128>(L + 1, 0));
    for (int i = 0; i < L; i++) {
        u128 v = 0;
        for (int j = i; j < L; j++) {
            v = v * 10 + (s[j] - '0');
            val[i][j + 1] = v;
        }
    }
    vector<vector<u128>> dp(L + 1, vector<u128>(K + 2, 0));
    vector<vector<char>> has(L + 1, vector<char>(K + 2, 0));
    for (int i = 1; i <= L; i++) { dp[i][1] = val[0][i]; has[i][1] = 1; }
    for (int p = 2; p <= K + 1; p++) {
        for (int i = p; i <= L; i++) {
            for (int j = p - 1; j < i; j++) {
                if (!has[j][p - 1]) continue;
                u128 cand = dp[j][p - 1] * val[j][i];
                if (!has[i][p] || cand > dp[i][p]) {
                    dp[i][p] = cand;
                    has[i][p] = 1;
                }
            }
        }
    }
    cout << toString(dp[L][K + 1]) << "\n";
    return 0;
}
