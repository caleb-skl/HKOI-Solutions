#include <bits/stdc++.h>
using namespace std;

// NP1403: the value at (i, j) of the clockwise spiral.
// The cell lies on layer k = min(i, j, n-i+1, n-j+1); the
// layers outside it contain n^2 - s^2 cells where
// s = n - 2k + 2 is the side of the layer's square, so the
// layer starts at its top-left corner (k, k) with
// start = n^2 - s^2 + 1. Walk the offset along the layer's
// four sides.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("matrix.in", "r", stdin)) return 0;
    if (!freopen("matrix.out", "w", stdout)) return 0;
    long long n, i, j;
    if (!(cin >> n >> i >> j)) return 0;
    long long k = min(min(i, j), min(n - i + 1, n - j + 1));
    long long s = n - 2 * k + 2;
    long long start = n * n - s * s + 1;
    long long off;
    if (i == k) {
        off = j - k;                                   // top row, left to right
    } else if (j == k + s - 1) {
        off = (s - 1) + (i - k);                       // right column, top to bottom
    } else if (i == k + s - 1) {
        off = 2 * (s - 1) + (k + s - 1 - j);           // bottom row, right to left
    } else {
        off = 3 * (s - 1) + (k + s - 1 - i);           // left column, bottom to top
    }
    cout << start + off << "\n";
    return 0;
}
