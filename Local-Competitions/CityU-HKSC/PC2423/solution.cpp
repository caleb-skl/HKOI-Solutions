#include <bits/stdc++.h>
using namespace std;

// PC2423: aircraft i moves linearly, x_i(t) = X_i + vx_i t,
// y_i(t) = Y_i + vy_i t with (vx, vy) a cardinal direction
// of speed 1. The photo perimeter at integer time t >= 0
// is 2 (Wx(t) + Wy(t)), where Wx is the x-extent (max of
// lines minus min of lines, hence convex in t) and Wy the
// y-extent. The sum f(t) = Wx(t) + Wy(t) is convex, so its
// integer differences are non-decreasing; binary-search
// the first t with f(t + 1) - f(t) >= 0. All breakpoints
// satisfy |t| <= 2e9 (coordinate differences over speed
// differences of at least 1), and beyond them the slope
// of f is >= 0, so the search range [0, 2e9 + 2] is safe.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> X(N), Y(N), VX(N), VY(N);
    for (int i = 0; i < N; i++) {
        char d;
        cin >> X[i] >> Y[i] >> d;
        VX[i] = (d == 'E') ? 1 : (d == 'W') ? -1 : 0;
        VY[i] = (d == 'N') ? 1 : (d == 'S') ? -1 : 0;
    }
    auto f = [&](long long t) -> long long {
        long long mnx = LLONG_MAX, mxx = LLONG_MIN, mny = LLONG_MAX, mxy = LLONG_MIN;
        for (int i = 0; i < N; i++) {
            long long x = X[i] + VX[i] * t;
            long long y = Y[i] + VY[i] * t;
            mnx = min(mnx, x); mxx = max(mxx, x);
            mny = min(mny, y); mxy = max(mxy, y);
        }
        return (mxx - mnx) + (mxy - mny);
    };
    long long lo = 0, hi = 2000000002LL;  // f(hi + 1) - f(hi) >= 0 guaranteed
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (f(mid + 1) - f(mid) >= 0) hi = mid;
        else lo = mid + 1;
    }
    cout << 2 * f(lo) << "\n";
    return 0;
}
