#include <bits/stdc++.h>
using namespace std;

// NP1421: the transmitter centre sits at one of the
// 129 x 129 intersections (the number of optimal schemes
// is finite only then, and the statement's diagram shows
// the centre on an intersection). A centre (X, Y) covers a
// place at (x, y) iff |X - x| <= d and |Y - y| <= d (the
// square of side 2d, boundary included). With n <= 20
// places, trying every centre is 129^2 * 20 operations.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("wireless.in", "r", stdin)) return 0;
    if (!freopen("wireless.out", "w", stdout)) return 0;
    int d, n;
    if (!(cin >> d)) return 0;
    if (!(cin >> n)) return 0;
    vector<int> xs(n), ys(n);
    vector<long long> ks(n);
    for (int i = 0; i < n; i++) cin >> xs[i] >> ys[i] >> ks[i];
    long long best = -1;
    long long ways = 0;
    for (int X = 0; X <= 128; X++) {
        for (int Y = 0; Y <= 128; Y++) {
            long long tot = 0;
            for (int i = 0; i < n; i++) {
                if (abs(X - xs[i]) <= d && abs(Y - ys[i]) <= d) tot += ks[i];
            }
            if (tot > best) { best = tot; ways = 1; }
            else if (tot == best) { ways++; }
        }
    }
    cout << ways << ' ' << best << "\n";
    return 0;
}
