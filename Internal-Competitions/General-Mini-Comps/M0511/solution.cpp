// M0511 Competition II
// Assign team A's students to the rounds (team B's order is
// fixed, but only the multiset of B matters) to maximise
// wins - losses; a round pays +1 / 0 / -1 by comparing AQs.
// Sort both teams ascending and play B from STRONGEST to
// weakest; an optimal play always answers with A's weakest
// or strongest remaining student (Tian Ji exchange
// argument), giving an O(N^2) DP over (taken from the
// bottom, taken from the top).  Processing B weakest-first
// instead would be wrong: against the weakest B the optimal
// answer can be a middle A ("just strong enough"), which the
// end-pointer state cannot express.  N <= 5000.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> A(N), B(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    for (int i = 0; i < N; i++) cin >> B[i];
    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    auto cmp = [](int a, int b) { return (a > b) - (a < b); };
    const int NEG = -1e9;
    // dp[l][t]: l taken from the bottom, t from the top;
    // rounds played = l + t, next opponent is B[N - 1 - (l + t)]
    // (strongest remaining B student).
    vector<vector<int>> dp(N + 1, vector<int>(N + 1, NEG));
    dp[0][0] = 0;
    for (int k = 0; k < N; k++) {
        for (int l = 0; l <= k; l++) {
            int t = k - l;
            int val = dp[l][t];
            if (val == NEG) continue;
            int b = B[N - 1 - k];
            // use weakest remaining A[l]
            dp[l + 1][t] = max(dp[l + 1][t], val + cmp(A[l], b));
            // use strongest remaining A[N - 1 - t]
            dp[l][t + 1] = max(dp[l][t + 1], val + cmp(A[N - 1 - t], b));
        }
    }
    int ans = NEG;
    for (int l = 0; l <= N; l++) ans = max(ans, dp[l][N - l]);
    cout << ans << "\n";
    return 0;
}
