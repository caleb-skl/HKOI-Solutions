#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("bus.in", "r", stdin)) return 0;
    if (!freopen("bus.out", "w", stdout)) return 0;
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<int> t(n);
    int T = 0;
    for (int i = 0; i < n; i++) {
        cin >> t[i];
        T = max(T, t[i]);
    }
    int LIM = T + m;
    vector<long long> PC(LIM + 1, 0), PS(LIM + 1, 0);
    vector<long long> cnt(LIM + 1, 0);
    for (int x : t) cnt[x]++;
    for (int i = 0; i <= LIM; i++) {
        PC[i] = cnt[i] + (i ? PC[i - 1] : 0);
        PS[i] = cnt[i] * i + (i ? PS[i - 1] : 0);
    }
    const long long INF = (long long)4e18;
    vector<long long> g(LIM + 1, INF);
    // Convex hull trick: lines slope = -PC[t'], intercept = g[t'] + PS[t'],
    // added in order of non-increasing slope, queried at increasing x.
    deque<pair<long long, long long>> hull; // (slope, intercept)
    auto bad = [&](pair<long long, long long> l1, pair<long long, long long> l2,
                   pair<long long, long long> l3) {
        // (b3 - b1) * (m1 - m2) <= (b2 - b1) * (m1 - m3)  -- use __int128
        __int128 left = (__int128)(l3.second - l1.second) * (l1.first - l2.first);
        __int128 right = (__int128)(l2.second - l1.second) * (l1.first - l3.first);
        return left <= right;
    };
    auto addLine = [&](long long slope, long long inter) {
        pair<long long, long long> nl = {slope, inter};
        if (!hull.empty() && hull.back().first == slope) {
            if (hull.back().second <= inter) return;
            hull.pop_back();
        }
        while (hull.size() >= 2 && bad(hull[hull.size() - 2], hull[hull.size() - 1], nl))
            hull.pop_back();
        hull.push_back(nl);
    };
    auto query = [&](long long x) {
        long long best = INF;
        while (hull.size() >= 2) {
            __int128 v0 = (__int128)hull[0].first * x + hull[0].second;
            __int128 v1 = (__int128)hull[1].first * x + hull[1].second;
            if (v1 <= v0) hull.pop_front();
            else break;
        }
        if (!hull.empty())
            best = (long long)((__int128)hull[0].first * x + hull[0].second);
        return best;
    };
    for (int tt = 0; tt <= LIM; tt++) {
        // first-bus option: everyone arrived by tt waits until tt
        long long best = PC[tt] * tt - PS[tt];
        int tp = tt - m;
        if (tp >= 0 && g[tp] < INF) addLine(-PC[tp], g[tp] + PS[tp]);
        if (tp >= 0 && !hull.empty()) {
            long long v = query(tt);
            if (v < INF) best = min(best, PC[tt] * tt - PS[tt] + v);
        }
        g[tt] = best;
    }
    long long ans = INF;
    for (int tt = T; tt <= LIM; tt++) ans = min(ans, g[tt]);
    cout << ans << "\n";
    return 0;
}
