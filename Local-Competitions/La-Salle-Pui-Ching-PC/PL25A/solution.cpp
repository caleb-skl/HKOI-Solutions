#include <bits/stdc++.h>
using namespace std;

// PL25A Advanced Preparations. DP over days: dp[p][s] = maximum
// number of Failed Predictions after processing some days with
// total rainfall s, where p = 1 iff the last day's rainfall was
// >= 200 (so the next day is suspended). A day with rainfall 0
// scores 1 iff p = 1. Transitions over r in {0} (p' = 0),
// [1, 199] (p' = 0) and [200, 350] (p' = 1) use sliding-window
// maxima. All layers are kept for reconstruction.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, S;
    if (!(cin >> N >> S)) return 0;
    const short NEG = -1;
    // layers[i][p][s]
    vector<array<vector<short>, 2>> dp(N + 1);
    for (int i = 0; i <= N; i++)
        for (int p = 0; p < 2; p++) dp[i][p].assign(S + 1, NEG);
    dp[0][0][0] = 0;
    vector<short> ndp0(S + 1), ndp1(S + 1);
    for (int i = 0; i < N; i++) {
        fill(ndp0.begin(), ndp0.end(), NEG);
        fill(ndp1.begin(), ndp1.end(), NEG);
        // best over previous p for each target class
        // r = 0 -> p' = 0, score += p
        for (int s = 0; s <= S; s++) {
            short best = NEG;
            for (int p = 0; p < 2; p++) {
                short v = dp[i][p][s];
                if (v == NEG) continue;
                best = max(best, (short)(v + (p ? 1 : 0)));
            }
            ndp0[s] = max(ndp0[s], best);
        }
        // r in [1,199] -> p' = 0, score += 0 ; r in [200,350] -> p' = 1
        for (int p = 0; p < 2; p++) {
            // sliding max of dp[i][p][s - r]
            deque<int> dq;
            for (int s = 0; s <= S; s++) {
                // add index s-1 (r = 1) ... window r in [1,199]: src in [s-199, s-1]
                int add = s - 1;
                if (add >= 0) {
                    while (!dq.empty() && dp[i][p][dq.back()] <= dp[i][p][add]) dq.pop_back();
                    dq.push_back(add);
                }
                while (!dq.empty() && dq.front() < s - 199) dq.pop_front();
                if (!dq.empty() && dp[i][p][dq.front()] != NEG)
                    ndp0[s] = max(ndp0[s], dp[i][p][dq.front()]);
            }
            dq.clear();
            for (int s = 0; s <= S; s++) {
                int add = s - 200;
                if (add >= 0) {
                    while (!dq.empty() && dp[i][p][dq.back()] <= dp[i][p][add]) dq.pop_back();
                    dq.push_back(add);
                }
                while (!dq.empty() && dq.front() < s - 350) dq.pop_front();
                if (!dq.empty() && dp[i][p][dq.front()] != NEG)
                    ndp1[s] = max(ndp1[s], dp[i][p][dq.front()]);
            }
        }
        dp[i + 1][0] = ndp0;
        dp[i + 1][1] = ndp1;
    }
    int pstar = dp[N][0][S] >= dp[N][1][S] ? 0 : 1;
    // reconstruct backwards
    vector<int> ans(N + 1, 0);
    int p = pstar, s = S;
    for (int i = N; i >= 1; i--) {
        int target = dp[i][p][s];
        bool found = false;
        for (int pp = 0; pp < 2 && !found; pp++) {
            if (p == 0) {
                // r = 0
                if (s <= S && dp[i - 1][pp][s] != NEG && dp[i - 1][pp][s] + (pp ? 1 : 0) == target) {
                    ans[i] = 0; p = pp; found = true; break;
                }
                for (int r = 1; r <= 199 && r <= s; r++) {
                    if (dp[i - 1][pp][s - r] == target) {
                        ans[i] = r; p = pp; s -= r; found = true; break;
                    }
                }
            } else {
                for (int r = 200; r <= 350 && r <= s; r++) {
                    if (dp[i - 1][pp][s - r] == target) {
                        ans[i] = r; p = pp; s -= r; found = true; break;
                    }
                }
            }
        }
        // found must hold
    }
    for (int i = 1; i <= N; i++) {
        if (i > 1) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}
