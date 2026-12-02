// M1813 Counting Good Strings
// DP over (last bit, current run length, j) where j is the length of the
// longest prefix of T matched as a subsequence so far (the greedy
// automaton: appending bit b advances j iff T[j] == b).  Runs reaching K
// are forbidden; states with j == M are dead (T already a subsequence)
// and excluded at the end.
#include <bits/stdc++.h>
using namespace std;
const int MOD = 1000000007;

int addmod(int a, int b) { int s = a + b; return s >= MOD ? s - MOD : s; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, K;
    if (!(cin >> N >> M >> K)) return 0;
    string S, T;
    cin >> S >> T;
    // dp[last][run][j]
    vector<vector<vector<int>>> dp(2, vector<vector<int>>(K + 1, vector<int>(M + 1, 0))),
                                 ndp(2, vector<vector<int>>(K + 1, vector<int>(M + 1, 0)));
    auto allowed = [&](int pos, int bit) {
        return S[pos] == '?' || S[pos] == char('0' + bit);
    };
    if (K > 1) {
        for (int b = 0; b <= 1; b++) if (allowed(0, b)) {
            int j = (M > 0 && T[0] == char('0' + b)) ? 1 : 0;
            dp[b][1][j] = addmod(dp[b][1][j], 1);
        }
    }
    for (int pos = 1; pos < N; pos++) {
        for (int l = 0; l < 2; l++) for (int r = 0; r <= K; r++) fill(ndp[l][r].begin(), ndp[l][r].end(), 0);
        for (int last = 0; last < 2; last++) {
            for (int run = 1; run < K; run++) {
                for (int j = 0; j <= M; j++) {
                    int cur = dp[last][run][j];
                    if (!cur) continue;
                    for (int b = 0; b <= 1; b++) if (allowed(pos, b)) {
                        int nrun = (b == last) ? run + 1 : 1;
                        if (nrun >= K) continue;
                        int nj = (j < M && T[j] == char('0' + b)) ? j + 1 : j;
                        ndp[b][nrun][nj] = addmod(ndp[b][nrun][nj], cur);
                    }
                }
            }
        }
        dp.swap(ndp);
    }
    long long ans = 0;
    if (N == 1) {
        // handled by the initialisation (loop above did not run)
    }
    for (int last = 0; last < 2; last++)
        for (int run = 1; run < K; run++)
            for (int j = 0; j < M; j++)
                ans += dp[last][run][j];
    cout << (ans % MOD) << "\n";
    return 0;
}
