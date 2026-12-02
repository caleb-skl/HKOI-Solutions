// M25DA Coin Toss
// The coin's centre is uniform over a tile (modulo the tiling).
// The coin avoids all edges iff its centre lands in the concentric
// square of side n - 2r inside the tile, so
// P = ((n - 2r) / n)^2 when 2r < n, and 0 otherwise.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    cout << setprecision(10) << fixed;
    while (T--) {
        double n, r;
        cin >> n >> r;
        double p = 0.0;
        if (2 * r < n) {
            double x = (n - 2 * r) / n;
            p = x * x;
        }
        cout << p << "\n";
    }
    return 0;
}
