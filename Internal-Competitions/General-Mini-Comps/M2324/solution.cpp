// M2324 Pascal's Challenge
//
// A subtriangle (n, l, r), with d = r - l and top row m = n - d,
// sums to
//     C(m, l) + C(n+1, l+1) + C(n+1, l+2) + ... + C(n+1, r).
// (Telescope C(i, j) = C(i+1, j) - C(i, j-1) over the triangle:
// the two shifted copies cancel except the base row of the
// down-shifted copy and the left edge of the left-shifted copy,
// and the left edge sums by the hockey-stick identity.)
//
// In particular the family (n, 0, 1) sums to exactly n + 2:
// the apex C(n-1, 0) = 1 plus the base C(n, 0) + C(n, 1) = n + 1.
// So every S >= 3 is attained by (S-2, 0, 1). A subtriangle with
// r > l sums to at least 1 + C(n+1, l+1) >= 3, and the only
// subtriangle of sum 1 needed is the single cell (0, 0, 0);
// S = 2 does not occur (as the sample confirms). Hence:
//   S = 1 -> "0 0 0", S = 2 -> "-1", S >= 3 -> (S-2, 0, 1).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long S;
    if (!(cin >> S)) return 0;
    if (S == 1) {
        cout << "0 0 0\n";
    } else if (S == 2) {
        cout << "-1\n";
    } else {
        cout << (S - 2) << " 0 1\n";
    }
    return 0;
}
