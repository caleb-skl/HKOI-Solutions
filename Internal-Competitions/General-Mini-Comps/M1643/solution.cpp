// M1643 Split the Sequence
// Total gain of the splitting process = sum over pairs of final parts of
// s_i * s_j = (S^2 - sum s_i^2) / 2, so maximising the gain means
// minimising the sum of squares of the part sums.
// f[t][i] = min over j<i of f[t-1][j] + (P_i - P_j)^2, P = prefix sums.
// Lines: slope -2*P_j, intercept f[t-1][j] + P_j^2; queries at x = P_i.
// P is non-decreasing, so a deque convex hull trick gives O(k n).
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
const int64 INF64 = (int64)4e18;

struct Line {
    int64 m; // slope
    int64 b; // intercept
    int64 value(int64 x) const { return m * x + b; } // |m*x| <= 2e9 * 1e9 = 2e18, plus b <= 2e18: may overflow!
};
// value can reach ~4e18 in magnitude; evaluate in __int128.
static inline __int128 value128(const Line& ln, int64 x) {
    return (__int128)ln.m * x + ln.b;
}
// l2 is unnecessary if intersection(l1,l2) >= intersection(l2,l3) (for min,
// slopes inserted in non-increasing order, queries increasing x).
static bool bad(const Line& l1, const Line& l2, const Line& l3) {
    // (b3 - b1) * (m1 - m2) <= (b2 - b1) * (m1 - m3)  -- standard cross form
    // Use the x-coordinate comparison: x12 >= x23  <=>  l2 is useless.
    // x12 = (b2 - b1) / (m1 - m2), x23 = (b3 - b2) / (m2 - m3); denominators > 0
    // when slopes are strictly decreasing. Handle with __int128.
    __int128 left = (__int128)(l2.b - l1.b) * (l2.m - l3.m);
    __int128 right = (__int128)(l3.b - l2.b) * (l1.m - l2.m);
    return left >= right;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    if (!(cin >> n >> k)) return 0;
    vector<int64> P(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        int64 a; cin >> a;
        P[i] = P[i - 1] + a;
    }
    int parts = k + 1;
    vector<int64> prev(n + 1, INF64), cur(n + 1, INF64);
    for (int i = 1; i <= n; i++) prev[i] = P[i] * P[i]; // one part
    // Actually prev must be f[1][i] = P_i^2; computed with __int128 safety:
    for (int i = 1; i <= n; i++) prev[i] = (int64)((__int128)P[i] * P[i]);
    for (int t = 2; t <= parts; t++) {
        fill(cur.begin(), cur.end(), INF64);
        deque<Line> hull;
        // insert j = t-1 (smallest feasible: t-1 parts need >= t-1 elements)
        auto addLine = [&](int j) {
            if (prev[j] >= INF64 / 2) return;
            Line nl{ -2 * P[j], (int64)((__int128)prev[j] + (__int128)P[j] * P[j]) };
            // equal slope: keep smaller intercept
            if (!hull.empty() && hull.back().m == nl.m) {
                if (hull.back().b <= nl.b) return;
                hull.pop_back();
            }
            while (hull.size() >= 2 && bad(hull[hull.size() - 2], hull[hull.size() - 1], nl))
                hull.pop_back();
            hull.push_back(nl);
        };
        addLine(t - 1);
        for (int i = t; i <= n; i++) {
            // query at x = P[i]
            while (hull.size() >= 2 && value128(hull[0], P[i]) >= value128(hull[1], P[i]))
                hull.pop_front();
            __int128 best = value128(hull[0], P[i]) + (__int128)P[i] * P[i];
            cur[i] = best > INF64 ? INF64 : (int64)best;
            addLine(i);
        }
        prev.swap(cur);
    }
    __int128 S = P[n];
    __int128 ans = (S * S - prev[n]) / 2;
    int64 out = (int64)ans;
    cout << out << "\n";
    return 0;
}
