#include <bits/stdc++.h>
using namespace std;

// NP1704 Hopscotch: binary search g; feasibility by a sliding
// window maximum DP over the cells in distance order.
// dp[i] = best total of a path ending at cell i; predecessors
// are the cells j < i with L <= x[i] - x[j] <= R, plus the
// start (position 0) when L <= x[i] <= R.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("jump.in", "r", stdin)) return 0;
    freopen("jump.out", "w", stdout);
    int n;
    long long d, k;
    if (!(cin >> n >> d >> k)) return 0;
    vector<long long> x(n), s(n);
    for (int i = 0; i < n; i++) cin >> x[i] >> s[i];
    const long long NEG = (long long)-4e18;
    vector<long long> dp(n);
    auto feasible = [&](long long g) -> bool {
        long long L = max(1LL, d - g), R = d + g;
        deque<int> win; // predecessors in the window, decreasing dp
        int lo = 0, hi = -1; // window = indices [lo, hi]
        long long best = NEG;
        for (int i = 0; i < n; i++) {
            while (hi + 1 < i && x[i] - x[hi + 1] >= L) {
                hi++;
                if (dp[hi] != NEG) {
                    while (!win.empty() && dp[win.back()] <= dp[hi]) win.pop_back();
                    win.push_back(hi);
                }
            }
            while (lo <= hi && x[i] - x[lo] > R) {
                if (!win.empty() && win.front() == lo) win.pop_front();
                lo++;
            }
            long long cur = NEG;
            if (!win.empty()) cur = dp[win.front()] + s[i];
            if (x[i] >= L && x[i] <= R) cur = max(cur, s[i]); // jump from start
            dp[i] = cur;
            best = max(best, cur);
        }
        return best >= k;
    };
    const long long HI = (long long)1e9 + 5;
    if (!feasible(HI)) {
        cout << -1 << "\n";
        return 0;
    }
    long long lo = -1, hi = HI; // feasible(hi) holds; answer in (lo, hi]
    while (hi - lo > 1) {
        long long mid = lo + (hi - lo) / 2;
        if (feasible(mid)) hi = mid; else lo = mid;
    }
    cout << hi << "\n";
    return 0;
}
