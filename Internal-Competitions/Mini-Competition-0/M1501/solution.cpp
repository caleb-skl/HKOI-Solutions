// M1501 Valentine Chocolates
// Rectangular configurations of N: ordered pairs (r, c)
// with r*c = N -- the divisor count d(N).
// Interleaved: total = 2rc - r - c + 1 = N with r, c >= 2,
// i.e. (2r - 1)(2c - 1) = 2N - 1; count ordered factor
// pairs of 2N - 1 with both factors >= 3, which is
// d(2N - 1) - 2 (and 0 when 2N - 1 = 1).
// Trial division up to sqrt(2N) ~ 65536 is instant.
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int64 divisorCount(int64 n) {
    int64 cnt = 1;
    for (int64 p = 2; p * p <= n; p += (p == 2 ? 1 : 2)) {
        int e = 0;
        while (n % p == 0) { n /= p; e++; }
        if (e) cnt *= (e + 1);
    }
    if (n > 1) cnt *= 2;
    return cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int64 N;
    if (!(cin >> N)) return 0;
    int64 rect = divisorCount(N);
    int64 m = 2 * N - 1;
    int64 inter = (m == 1) ? 0 : divisorCount(m) - 2;
    cout << rect << ' ' << inter << "\n";
    return 0;
}
