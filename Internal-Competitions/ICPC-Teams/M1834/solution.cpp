// M1834 Sweet Candies
// B[i][j] = a_{(i+j) mod N}. In a rectangle, cells with the
// same i+j = s form one anti-diagonal whose length is a
// trapezoid function of s (rising, flat, falling). So a query
// is a sum over s in [x1+y1, x2+y2] of cnt(s) * a_{s mod N}
// with cnt affine in s on each of three segments. Prefix sums
// F1(t) = sum_{s<t} a_{s mod N} and F2(t) = sum_{s<t} s *
// a_{s mod N} over s in [0, 2N] make each segment O(1).
// Sums reach N^2 * 1e9 = 1e19, so __int128 is used throughout.
#include <bits/stdc++.h>
using namespace std;

string toString(__int128 x) {
    if (x == 0) return "0";
    string s;
    while (x > 0) {
        s.push_back(char('0' + int(x % 10)));
        x /= 10;
    }
    reverse(s.begin(), s.end());
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> a(N);
    for (int i = 0; i < N; i++) cin >> a[i];
    int SZ = 2 * N + 1;
    vector<__int128> F1(SZ + 1, 0), F2(SZ + 1, 0);
    for (int s = 0; s < SZ; s++) {
        __int128 v = a[s % N];
        F1[s + 1] = F1[s] + v;
        F2[s + 1] = F2[s] + (__int128)s * v;
    }
    // Sum_{s in [u, v)} (alpha + beta * s) * a_{s mod N}.
    auto rangeSum = [&](long long u, long long v, __int128 alpha, __int128 beta) -> __int128 {
        if (u >= v) return 0;
        return alpha * (F1[v] - F1[u]) + beta * (F2[v] - F2[u]);
    };
    int Q;
    cin >> Q;
    while (Q--) {
        long long x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        long long lo = x1 + y1, hi = x2 + y2;
        long long p = min(x1 + y2, x2 + y1);   // end of the rising part
        long long qq = max(x1 + y2, x2 + y1);  // start of the falling part
        long long m = min(x2 - x1, y2 - y1) + 1;
        __int128 ans = 0;
        // Rising: s in [lo, p], cnt = s - lo + 1.
        ans += rangeSum(lo, p + 1, (__int128)(1 - lo), (__int128)1);
        // Plateau: s in [p+1, qq-1], cnt = m.
        ans += rangeSum(p + 1, qq, (__int128)m, (__int128)0);
        // Falling: s in [qq, hi], cnt = hi - s + 1. When p == qq
        // the peak diagonal is already counted by the rising part.
        ans += rangeSum(max(qq, p + 1), hi + 1, (__int128)(hi + 1), (__int128)-1);
        cout << toString(ans) << "\n";
    }
    return 0;
}
