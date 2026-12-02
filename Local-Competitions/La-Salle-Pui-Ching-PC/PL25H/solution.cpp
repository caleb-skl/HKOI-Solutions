#include <bits/stdc++.h>
using namespace std;

// PL25H Hurricane Signal: the ray from C hits the unit disc
// around H iff its direction lies within asin(1/|HC|) of the
// direction C -> H (or |HC| <= 1, probability 1). Intersect
// that angular interval with [D-U, D+U] (mod 360) and divide
// by 2U.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    double Hx, Hy, Cx, Cy, D, U;
    if (!(cin >> Hx >> Hy)) return 0;
    cin >> Cx >> Cy;
    cin >> D >> U;
    double dx = Hx - Cx, dy = Hy - Cy;
    double dist = hypot(dx, dy);
    double ans;
    if (dist <= 1.0) {
        ans = 1.0;
    } else {
        const double RAD2DEG = 180.0 / acos(-1.0);
        double phi = atan2(dy, dx) * RAD2DEG;      // direction C -> H
        double alpha = asin(1.0 / dist) * RAD2DEG; // half-angle of hit cone
        double lo = D - U, hi = D + U;             // actual direction range
        double overlap = 0.0;
        for (double shift : {-360.0, 0.0, 360.0}) {
            double a = phi - alpha + shift, b = phi + alpha + shift;
            overlap = max(overlap, min(hi, b) - max(lo, a));
        }
        ans = max(0.0, overlap) / (2.0 * U);
    }
    cout.setf(ios::fixed);
    cout << setprecision(12) << ans << "\n";
    return 0;
}
