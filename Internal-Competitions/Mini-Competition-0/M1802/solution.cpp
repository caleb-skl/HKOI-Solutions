// M1802 Origami hearts
// A heart is folded from a 4:1 rectangle (ratio shown in
// the statement's diagram) and its area is 5/8 of that
// rectangle (fixed by the two samples).  Greedy: from an
// a x b piece (a >= b) cut the largest 4:1 rectangle,
// aligned with the long side, make the heart if its area
// is at least T, and repeat on the single rectangular
// residue.  Two regimes, both with constant heart area,
// are batched: a >= 4b cuts floor(a / 4b) blocks of
// 4b x b at once; b < a < 4b cuts the full width a with
// height a/4, shrinking b by a/4 (at most 3 such cuts
// before the regime changes, and each full cycle at
// least halves the long side).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long double T, W, H;
    if (!(cin >> T)) return 0;
    cin >> W >> H;
    long double a = max(W, H), b = min(W, H);
    long double total = 0;
    cout << fixed << setprecision(10);
    while (b > 0) {
        if (a >= 4 * b) {
            long double heart = 2.5L * b * b; // 5/8 of 4b x b
            if (heart < T) break;
            long double k = floor(a / (4 * b));
            if (k < 1) k = 1;
            total += k * heart;
            a -= 4 * b * k;
            if (a < b) swap(a, b);
        } else {
            long double heart = 5.0L * a * a / 32.0L; // 5/8 of a x a/4
            if (heart < T) break;
            total += heart;
            b -= a / 4;
            // piece is now a x b with b possibly <= a/4; a stays the long side
        }
    }
    double out = (double)total;
    cout << out + 0.0L << "\n";
    return 0;
}
