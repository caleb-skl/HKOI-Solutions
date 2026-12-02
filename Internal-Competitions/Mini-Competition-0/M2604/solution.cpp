// M2604 The Final Glimpse
// Cupid's speed depends only on his distance r from the
// origin, so the least time to reach radius r is
// integral_0^r du / v(u), and his reachable set at time
// t >= C is the disk of radius rho(t - C) about the origin,
// rho piecewise linear with slopes B_j and breakpoints at
// the zone-crossing times.  Hence the least distance at
// time t is max(0, |P(t)| - rho(t - C)), and the answer is
// max(0, min_t (|P(t)| - rho(t - C))) over [C, t_end).
// Merging Psyche's segment boundaries with the zone
// boundaries gives O(N + K) intervals on which
// f(t) = |P(t)| - rho(t - C) is convex (norm of an affine
// function minus a linear function); ternary search each.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    double A, C;
    if (!(cin >> N >> K >> A >> C)) return 0;
    vector<double> px(N + 1, 0), py(N + 1, 0);
    for (int i = 1; i <= N; i++) cin >> px[i] >> py[i];
    vector<double> B(K + 2, 0), R(K + 2, 0);
    for (int j = 1; j <= K; j++) cin >> B[j];
    for (int j = 1; j <= K; j++) cin >> R[j];
    // Psyche segments: [ts, te], start point, velocity
    struct Seg { double ts, te, x0, y0, vx, vy; };
    vector<Seg> segs;
    double tcur = 0;
    for (int i = 1; i <= N; i++) {
        double dx = px[i] - px[i - 1], dy = py[i] - py[i - 1];
        double len = hypot(dx, dy);
        double dur = len / A;
        segs.push_back({tcur, tcur + dur, px[i - 1], py[i - 1], dx / len * A, dy / len * A});
        tcur += dur;
    }
    double tEnd = tcur;
    // zone breakpoints in Cupid time tau: zone j on [zt[j], zt[j+1])
    vector<double> zt(K + 2, 0), zr(K + 2, 0);
    for (int j = 1; j <= K; j++) {
        zr[j] = R[j];
        if (j > 1) zt[j] = zt[j - 1] + (R[j] - R[j - 1]) / B[j - 1];
    }
    zt[K + 1] = numeric_limits<double>::infinity();
    auto rho = [&](double tau, int j) {
        return zr[j] + B[j] * (tau - zt[j]);
    };
    double best = numeric_limits<double>::infinity();
    int j = 1; // zone pointer (in t: zone j covers [C + zt[j], C + zt[j+1]))
    for (auto& s : segs) {
        double a = max(s.ts, C), b = min(s.te, tEnd);
        if (a >= tEnd) break;
        if (b <= a && s.te <= C) continue;
        // walk zones overlapping [a, b]
        while (j <= K && C + zt[j + 1] <= a) j++;
        int jj = j;
        double cur = a;
        while (cur < b && jj <= K) {
            double nxt = min(b, C + zt[jj + 1]);
            if (nxt > cur) {
                auto f = [&](double t) {
                    double X = s.x0 + s.vx * (t - s.ts);
                    double Y = s.y0 + s.vy * (t - s.ts);
                    return hypot(X, Y) - rho(t - C, jj);
                };
                double lo = cur, hi = nxt;
                for (int it = 0; it < 90; it++) {
                    double m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
                    if (f(m1) < f(m2)) hi = m2; else lo = m1;
                }
                best = min({best, f(cur), f(nxt), f((lo + hi) / 2)});
                cur = nxt;
            }
            jj++;
        }
    }
    double ans = max(0.0, best);
    cout.setf(ios::fixed);
    cout << setprecision(9) << ans << "\n";
    return 0;
}
