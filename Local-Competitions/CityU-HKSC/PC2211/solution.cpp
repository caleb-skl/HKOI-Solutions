#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// PC2211: count integers in [1, N] whose decimal
// representation contains the digit 7. Digit DP over
// the digits of N (tight / started / hasSeven).

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll N;
    if (!(cin >> N)) return 0;
    string s = to_string(N);
    int L = s.size();
    // dp[pos][tight][started][has]
    ll dp[20][2][2][2];
    ll ndp[20][2][2][2];
    memset(dp, 0, sizeof dp);
    dp[0][1][0][0] = 1;
    for (int pos = 0; pos < L; pos++) {
        memset(ndp, 0, sizeof ndp);
        for (int t = 0; t < 2; t++)
            for (int st = 0; st < 2; st++)
                for (int h = 0; h < 2; h++) {
                    ll cur = dp[pos][t][st][h];
                    if (!cur) continue;
                    int lim = t ? s[pos] - '0' : 9;
                    for (int d = 0; d <= lim; d++) {
                        int nt = t && (d == lim);
                        int nst = st || d != 0;
                        int nh = h || (nst && d == 7);
                        ndp[pos + 1][nt][nst][nh] += cur;
                    }
                }
        memcpy(dp, ndp, sizeof dp);
    }
    ll ans = 0;
    for (int t = 0; t < 2; t++)
        for (int st = 0; st < 2; st++) ans += dp[L][t][st][1];
    cout << ans << "\n";
    return 0;
}
