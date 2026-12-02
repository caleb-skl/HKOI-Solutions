// M1836 Play with Lines (NWERC 2014)
// Decide whether some line contains at least k = ceil(n*p/100)
// of the points (distinct). If n is small this is checked
// exactly from every point. Otherwise a randomised test: if a
// heavy line exists, a uniformly random point lies on it with
// probability at least k/n, and from such a point the line is
// the largest group of equal directions to the other points.
// Enough trials make the error probability negligible; false
// positives are impossible since a reported line is counted
// exactly.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long n, p;
    if (!(cin >> n >> p)) return 0;
    vector<long long> xs(n), ys(n);
    for (long long i = 0; i < n; i++) cin >> xs[i] >> ys[i];
    long long k = (n * p + 99) / 100;
    if (k <= 2) { cout << "possible\n"; return 0; }
    vector<pair<long long,long long>> dirs;
    dirs.reserve(max<long long>(0, n - 1));
    auto maxThrough = [&](long long idx) -> long long {
        dirs.clear();
        for (long long j = 0; j < n; j++) {
            if (j == idx) continue;
            long long dx = xs[j] - xs[idx], dy = ys[j] - ys[idx];
            long long g = std::gcd(std::llabs(dx), std::llabs(dy));
            dx /= g; dy /= g;
            if (dx < 0 || (dx == 0 && dy < 0)) { dx = -dx; dy = -dy; }
            dirs.emplace_back(dx, dy);
        }
        sort(dirs.begin(), dirs.end());
        long long best = 0, run = 0;
        for (size_t t = 0; t < dirs.size(); t++) {
            run = (t > 0 && dirs[t] == dirs[t - 1]) ? run + 1 : 1;
            best = max(best, run);
        }
        return best + 1;  // including idx itself
    };
    if (n <= 700) {
        for (long long i = 0; i < n; i++)
            if (maxThrough(i) >= k) { cout << "possible\n"; return 0; }
        cout << "impossible\n";
        return 0;
    }
    double rho = (double)k / (double)n;              // >= p/100 >= 0.2 by the constraints
    long long trials = (long long)ceil(16.2 / rho) + 2;
    trials = max<long long>(trials, 30);
    trials = min<long long>(trials, 250);
    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count() ^ 0x1836ULL);
    uniform_int_distribution<long long> pick(0, n - 1);
    for (long long t = 0; t < trials; t++) {
        if (maxThrough(pick(rng)) >= k) { cout << "possible\n"; return 0; }
    }
    cout << "impossible\n";
    return 0;
}
