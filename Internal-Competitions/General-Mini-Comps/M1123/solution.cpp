// M1123 Wall Explosion
// A bomb removes the current top brick from every column of a
// contiguous range (all of which must still have bricks).  Any
// multiset of ranges whose coverage count at column i equals H_i
// is realisable, and the minimum number of ranges with given
// coverage counts is the total upward variation of the histogram:
// sum over i of max(0, H_i - H_{i-1}) with H_0 = 0.  (Equivalently:
// summed over levels, the number of contiguous column segments
// reaching that level.)  The answer can reach 1e14, so use 64-bit.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    long long ans = 0, prev = 0;
    for (int i = 0; i < N; i++) {
        long long h;
        cin >> h;
        if (h > prev) ans += h - prev;
        prev = h;
    }
    cout << ans << "\n";
    return 0;
}
