// M223H Hunger Game
// The player moves on the cycle graph with additional
// "opposite" edges (i to i + N/2). For two segments at cyclic
// distance d (0 <= d <= N/2), the graph distance is
// min(d, 1 + N/2 - d): either walk along the cycle, or take one
// opposite jump and walk the rest (two jumps cancel out).
// Sort the presents by time (presents sharing a time and a
// segment are collected together, so their values are summed),
// then DP over the last collected present: present j can follow
// present i iff dist(loc_i, loc_j) <= T_j - T_i, and the walk
// starts at segment 1 at time 0. O(M^2) for M <= 5000.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    struct Present { long long T; int loc; long long v; };
    vector<Present> ps(M);
    for (int i = 0; i < M; i++) cin >> ps[i].T >> ps[i].loc >> ps[i].v;
    sort(ps.begin(), ps.end(), [](const Present& a, const Present& b) {
        if (a.T != b.T) return a.T < b.T;
        return a.loc < b.loc;
    });
    vector<Present> ev;
    for (auto& p : ps) {
        if (!ev.empty() && ev.back().T == p.T && ev.back().loc == p.loc) ev.back().v += p.v;
        else ev.push_back(p);
    }
    auto dist = [&](int a, int b) {
        int d = abs(a - b);
        d = min(d, N - d);
        return min(d, 1 + N / 2 - d);
    };
    const long long NEG = -(1LL << 60);
    int E = ev.size();
    vector<long long> dp(E, NEG);
    long long ans = 0;
    for (int j = 0; j < E; j++) {
        long long best = NEG;
        if (dist(1, ev[j].loc) <= ev[j].T) best = 0;
        for (int i = 0; i < j; i++) {
            if (dp[i] == NEG) continue;
            if (dist(ev[i].loc, ev[j].loc) <= ev[j].T - ev[i].T)
                best = max(best, dp[i]);
        }
        if (best != NEG) {
            dp[j] = best + ev[j].v;
            ans = max(ans, dp[j]);
        }
    }
    cout << ans << "\n";
    return 0;
}
