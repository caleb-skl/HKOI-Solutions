// PL23C - Cross Across the Grid
// The centre cell lies on both diagonals and never changes, so every
// diagonal cell must end up showing the centre letter. The ring
// layers are independent. For one ring, list its cells in cyclic
// order starting at a corner; the four diagonal cells of the ring
// are at indices 0, d, 2d, 3d, where d is the side length minus one.
// After a rotation, the letters landing on the corners are those at
// indices rho, rho + d, rho + 2d, rho + 3d for some residue
// rho in [0, d) (which residue depends on the shift), and every
// residue is attainable. A residue works iff all four of those cells
// already hold the centre letter; its cheapest shift costs
// min(rho, d - rho). Sum the layer minima. If some layer has no
// working residue, print -1.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<string> g(N);
    for (int i = 0; i < N; i++) cin >> g[i];
    if (N == 1) { cout << 0 << "\n"; return 0; }
    char target = g[N / 2][N / 2];
    long long total = 0;
    for (int layer = 0; layer < N / 2; layer++) {
        int lo = layer, hi = N - 1 - layer;
        int side = hi - lo;          // steps between adjacent corners
        vector<char> ring;
        ring.reserve(4 * side);
        for (int j = lo; j <= hi; j++) ring.push_back(g[lo][j]);        // top row
        for (int i = lo + 1; i <= hi; i++) ring.push_back(g[i][hi]);    // right col
        for (int j = hi - 1; j >= lo; j--) ring.push_back(g[hi][j]);    // bottom row
        for (int i = hi - 1; i > lo; i--) ring.push_back(g[i][lo]);     // left col
        int best = INT_MAX;
        for (int rho = 0; rho < side; rho++) {
            if (ring[rho] == target && ring[rho + side] == target &&
                ring[rho + 2 * side] == target && ring[rho + 3 * side] == target)
                best = min(best, min(rho, side - rho));
        }
        if (best == INT_MAX) { cout << -1 << "\n"; return 0; }
        total += best;
    }
    cout << total << "\n";
    return 0;
}
