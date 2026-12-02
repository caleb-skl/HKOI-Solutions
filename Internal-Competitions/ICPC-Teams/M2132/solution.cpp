// M2132 Core Area
//
// Given N disks (N <= 10) with integer centres in [0,10]x[0,10] and integer
// radii 1..5, find the area of their intersection.
//
// For a fixed x, each disk that covers x contributes a vertical interval
// [y_i - h_i(x), y_i + h_i(x)] with h_i(x) = sqrt(r_i^2 - (x - x_i)^2).
// The intersection's vertical extent is
//   L(x) = max(0, min_i top_i(x) - max_i bottom_i(x)),
// and the answer is the integral of L over [0, 10]. L is continuous and
// piecewise smooth; its only kinks are at x-coordinates where two boundary
// arcs cross or a circle starts/ends, i.e. at x_i +/- r_i and at the
// x-coordinates of pairwise circle intersection points. We split the
// integration range at all those points and run adaptive Simpson on each
// piece, which easily reaches ~1e-9 accuracy (the judge allows 0.1).

#include <bits/stdc++.h>
using namespace std;

int N;
vector<double> X, Y, R;

// Vertical extent of the common intersection at abscissa x.
double L(double x) {
    double lo = -1e100, hi = 1e100;
    for (int i = 0; i < N; ++i) {
        double dx = x - X[i];
        double rem = R[i] * R[i] - dx * dx;
        if (rem < 0) return 0.0;  // this disk does not reach x
        double h = sqrt(max(0.0, rem));
        lo = max(lo, Y[i] - h);
        hi = min(hi, Y[i] + h);
        if (hi <= lo) return 0.0;
    }
    return hi - lo;
}

double simpson(double a, double b, double fa, double fm, double fb) {
    return (b - a) * (fa + 4.0 * fm + fb) / 6.0;
}

double adapt(double a, double b, double fa, double fm, double fb,
             double whole, double eps, int depth) {
    double m = 0.5 * (a + b);
    double lm = 0.5 * (a + m), rm = 0.5 * (m + b);
    double flm = L(lm), frm = L(rm);
    double left = simpson(a, m, fa, flm, fm);
    double right = simpson(m, b, fm, frm, fb);
    double delta = left + right - whole;
    if (depth <= 0 || fabs(delta) <= 15.0 * eps)
        return left + right + delta / 15.0;
    return adapt(a, m, fa, flm, fm, left, eps / 2, depth - 1) +
           adapt(m, b, fm, frm, fb, right, eps / 2, depth - 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (!(cin >> N)) return 0;
    X.resize(N); Y.resize(N); R.resize(N);
    for (int i = 0; i < N; ++i) cin >> X[i] >> Y[i] >> R[i];

    // Breakpoints: range ends, circle left/right extremes, and
    // x-coordinates of pairwise circle intersection points.
    vector<double> bp = {0.0, 10.0};
    for (int i = 0; i < N; ++i) {
        bp.push_back(X[i] - R[i]);
        bp.push_back(X[i] + R[i]);
    }
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            double dx = X[j] - X[i], dy = Y[j] - Y[i];
            double d2 = dx * dx + dy * dy;
            double d = sqrt(d2);
            if (d == 0 || d > R[i] + R[j] || d < fabs(R[i] - R[j])) continue;
            double a = (d2 + R[i] * R[i] - R[j] * R[j]) / (2 * d);
            double h2 = R[i] * R[i] - a * a;
            double h = h2 <= 0 ? 0.0 : sqrt(h2);
            double xm = X[i] + a * dx / d;
            double off = h * dy / d;  // x-offset of the two crossing points
            bp.push_back(xm - off);
            bp.push_back(xm + off);
        }
    }
    sort(bp.begin(), bp.end());

    double ans = 0.0;
    for (size_t k = 0; k + 1 < bp.size(); ++k) {
        double a = max(bp[k], 0.0), b = min(bp[k + 1], 10.0);
        if (b - a < 1e-12) continue;
        double m = 0.5 * (a + b);
        double fa = L(a), fm = L(m), fb = L(b);
        double whole = simpson(a, b, fa, fm, fb);
        ans += adapt(a, b, fa, fm, fb, whole, 1e-10, 30);
    }

    cout.setf(ios::fixed);
    cout << setprecision(7) << ans << "\n";
    return 0;
}
