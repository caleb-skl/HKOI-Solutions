// M25DB Sum Divisors
// sigma(x) (sum of divisors) is odd iff x is a perfect square or
// twice a perfect square: sigma is multiplicative, sigma(2^e) is
// always odd, and for odd p, sigma(p^e) is a sum of e+1 odd terms,
// odd iff e is even. So sigma(x) is odd iff every odd prime has
// even exponent in x, i.e. x = 2^a * (odd square) — a square when
// a is even and twice a square when a is odd. The two families are
// disjoint, so the count up to N is floor(sqrt(N)) +
// floor(sqrt(N/2)).
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int64 isqrt_int64(int64 n) {
    int64 r = sqrtl((long double)n);
    while ((__int128)(r + 1) * (r + 1) <= n) ++r;
    while ((__int128)r * r > n) --r;
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int64 N; cin >> N;
        cout << isqrt_int64(N) + isqrt_int64(N / 2) << "\n";
    }
    return 0;
}
