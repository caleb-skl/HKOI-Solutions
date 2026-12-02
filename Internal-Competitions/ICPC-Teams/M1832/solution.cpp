// M1832 Defending Earth
// Count #{0 <= x_i <= a_i, sum x_i = S} by inclusion-exclusion
// over the caps: sum_{T subseteq [N]} (-1)^|T| *
// C(S - sum_{i in T} (a_i + 1) + N - 1, N - 1), with N <= 16 so
// 2^N subsets. The binomial has numerator degree N - 1 <= 15,
// evaluated mod 1e9+7 as a product of N - 1 consecutive terms
// divided by (N - 1)! (valid for large S by Lucas, since
// N - 1 < MOD).
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;

long long modpow(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

// C(n, k) for 0 <= k <= 15 and any integer n (0 if n < k or n < 0), mod MOD.
long long binom(long long n, int k) {
    if (k < 0) return 0;
    if (n < k || n < 0) return 0;
    long long num = 1;
    long long nm = ((n % MOD) + MOD) % MOD;
    for (int i = 0; i < k; i++) num = num * ((nm - i + MOD) % MOD) % MOD;
    long long den = 1;
    for (int i = 2; i <= k; i++) den = den * i % MOD;
    return num * modpow(den, MOD - 2) % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long S;
    if (!(cin >> N >> S)) return 0;
    vector<long long> a(N);
    for (int i = 0; i < N; i++) cin >> a[i];
    long long ans = 0;
    int SZ = 1 << N;
    vector<long long> sub(SZ, 0);
    for (int mask = 1; mask < SZ; mask++) {
        int b = __builtin_ctz((unsigned)mask);
        sub[mask] = sub[mask ^ (1 << b)] + a[b] + 1;
    }
    for (int mask = 0; mask < SZ; mask++) {
        long long term = binom(S - sub[mask] + N - 1, N - 1);
        if (__builtin_popcount((unsigned)mask) % 2 == 0) ans = (ans + term) % MOD;
        else ans = (ans - term + MOD) % MOD;
    }
    cout << ans << "\n";
    return 0;
}
