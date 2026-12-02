#include <bits/stdc++.h>
using namespace std;

// NP1413: DP over positions. dp[h] = minimum clicks to
// arrive at the current position x with height h (INF if
// unreachable); the start allows every height 1..m at cost
// 0. For the step x -> x+1, with rise X and fall Y at x:
//   fall: ndp[h - Y] = min(ndp[h - Y], dp[h]) for h - Y >= 1;
//   rise: first compute, within position x, the click
//   closure C[h] = min clicks to be at height h after >= 1
//   clicks: seed C[min(m, h + X)] = dp[h] + 1, then one
//   ascending pass C[min(m, h + X)] = min(..., C[h] + 1)
//   (rise edges go from lower to higher heights, the cap at
//   m aside, so a single ascending sweep is exact);
//   then ndp[h] = min(ndp[h], C[h]).
// Heights at a pipe position P must satisfy L < h < H
// strictly (touching the pipe fails). If position n is
// reachable, the answer is 1 and the minimum clicks there;
// otherwise it is 0 and the number of pipes at positions
// <= the furthest reachable position.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("bird.in", "r", stdin)) return 0;
    if (!freopen("bird.out", "w", stdout)) return 0;
    int n, m, k;
    if (!(cin >> n >> m >> k)) return 0;
    vector<int> X(n), Y(n);
    for (int i = 0; i < n; i++) cin >> X[i] >> Y[i];
    vector<int> pipeL(n + 1, -1), pipeH(n + 1, -1);
    vector<int> pipePos;
    for (int i = 0; i < k; i++) {
        int P, L, H;
        cin >> P >> L >> H;
        pipeL[P] = L;
        pipeH[P] = H;
        pipePos.push_back(P);
    }
    const int INF = 1e9;
    vector<int> dp(m + 2, INF), ndp(m + 2, INF), C(m + 2, INF);
    for (int h = 1; h <= m; h++) dp[h] = 0;
    int furthest = 0;
    for (int x = 0; x < n; x++) {
        fill(ndp.begin(), ndp.end(), INF);
        // fall
        for (int h = 1; h <= m; h++) {
            if (dp[h] == INF) continue;
            int nh = h - Y[x];
            if (nh >= 1) ndp[nh] = min(ndp[nh], dp[h]);
        }
        // rise: click closure at position x
        fill(C.begin(), C.end(), INF);
        for (int h = 1; h <= m; h++) {
            if (dp[h] == INF) continue;
            int nh = min(m, h + X[x]);
            C[nh] = min(C[nh], dp[h] + 1);
        }
        for (int h = 1; h <= m; h++) {
            if (C[h] == INF) continue;
            int nh = min(m, h + X[x]);
            if (C[h] + 1 < C[nh]) C[nh] = C[h] + 1;
        }
        for (int h = 1; h <= m; h++) ndp[h] = min(ndp[h], C[h]);
        // pipe filter at x + 1
        if (pipeL[x + 1] >= 0) {
            for (int h = 1; h <= m; h++) {
                if (!(h > pipeL[x + 1] && h < pipeH[x + 1])) ndp[h] = INF;
            }
        }
        dp.swap(ndp);
        bool any = false;
        for (int h = 1; h <= m; h++) if (dp[h] < INF) { any = true; break; }
        if (any) furthest = x + 1;
        else break;
    }
    int best = INF;
    for (int h = 1; h <= m; h++) best = min(best, dp[h]);
    if (furthest == n && best < INF) {
        cout << 1 << "\n" << best << "\n";
    } else {
        int cnt = 0;
        for (int P : pipePos) if (P <= furthest) cnt++;
        cout << 0 << "\n" << cnt << "\n";
    }
    return 0;
}
