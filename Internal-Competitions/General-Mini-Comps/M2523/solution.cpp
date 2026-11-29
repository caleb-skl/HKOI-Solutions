#include <bits/stdc++.h>
using namespace std;

// M2523 Exciting Auction.
// Revealing a set R of bit positions (in any order) leaves bidder i in
// the auction iff V_i >= max_j (V_j & R): bidder i can prove their bid
// is not the highest exactly when some other bid's revealed bits alone
// (all unrevealed bits set to 0) already exceed V_i. So the number of
// withdrawals when a new bit joins R depends only on the sets, and the
// problem becomes a DP over subsets of the K bit positions:
//   dp[R] = max excitement for revealing exactly the set R,
//   dp[R + bit] = max(dp[R + bit], dp[R] + E[alive(R) - alive(R + bit)]).
// alive(R) for all 2^K sets is computed with two SOS DPs:
//   has[s]  = some bid has all bits of s;
//   M(R)    = max submask s of R with has[s]  (= max_j (V_j & R));
//   alive(R) = #{i : V_i >= M(R)} via suffix counts of the bid values.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    if (!(cin >> N >> K)) return 0;
    vector<int> V(N);
    for (int i = 0; i < N; i++) cin >> V[i];
    vector<long long> E(N + 1, 0); // E[x] for x withdrawals; E[0] = 0
    for (int i = 1; i <= N; i++) cin >> E[i];
    int SZ = 1 << K;
    vector<int> cnt(SZ, 0);
    for (int v : V) cnt[v]++;
    vector<char> has(SZ);
    for (int s = 0; s < SZ; s++) has[s] = cnt[s] > 0;
    for (int b = 0; b < K; b++)
        for (int mask = 0; mask < SZ; mask++)
            if (!(mask & (1 << b))) has[mask] = has[mask] | has[mask | (1 << b)];
    vector<int> best(SZ);
    for (int s = 0; s < SZ; s++) best[s] = has[s] ? s : -1;
    for (int b = 0; b < K; b++)
        for (int mask = 0; mask < SZ; mask++)
            if (mask & (1 << b)) best[mask] = max(best[mask], best[mask ^ (1 << b)]);
    vector<int> suffix(SZ + 1, 0);
    for (int v = SZ - 1; v >= 0; v--) suffix[v] = suffix[v + 1] + cnt[v];
    vector<int> alive(SZ);
    for (int mask = 0; mask < SZ; mask++) alive[mask] = suffix[best[mask]];
    const long long NEG = -1;
    vector<long long> dp(SZ, NEG);
    dp[0] = 0;
    for (int mask = 0; mask < SZ; mask++) {
        if (dp[mask] < 0) continue;
        for (int b = 0; b < K; b++) {
            if (mask & (1 << b)) continue;
            int nm = mask | (1 << b);
            int w = alive[mask] - alive[nm];
            dp[nm] = max(dp[nm], dp[mask] + E[w]);
        }
    }
    cout << dp[SZ - 1] << "\n";
    return 0;
}
