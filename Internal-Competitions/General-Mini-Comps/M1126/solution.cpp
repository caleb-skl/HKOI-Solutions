// M1126 Density Index
// Sum over all unordered pairs of the squared Euclidean distance.
// (x_i - x_j)^2 summed over pairs equals N * sum(x^2) - (sum x)^2,
// and likewise for y.  With N up to 1e6 and |coordinates| up to
// 1e9 the result reaches ~1e30, far beyond 64 bits, so everything
// is accumulated in __int128 (max ~1.7e38) and printed in decimal.
#include <bits/stdc++.h>
using namespace std;

string toString(__int128 v) {
    if (v == 0) return "0";
    bool neg = v < 0;
    if (neg) v = -v;
    string s;
    while (v > 0) {
        int digit = (int)(v % 10);
        s.push_back('0' + digit);
        v /= 10;
    }
    if (neg) s.push_back('-');
    reverse(s.begin(), s.end());
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    if (!(cin >> N)) return 0;
    __int128 sx = 0, sy = 0, sxx = 0, syy = 0;
    for (long long i = 0; i < N; i++) {
        long long x, y;
        cin >> x >> y;
        sx += x;
        sy += y;
        sxx += (__int128)x * x;
        syy += (__int128)y * y;
    }
    __int128 ans = (__int128)N * sxx - sx * sx + (__int128)N * syy - sy * sy;
    cout << toString(ans) << "\n";
    return 0;
}
