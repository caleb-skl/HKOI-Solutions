// M1911 Neat Decimals (variant B)
//
// Given K, N, B, find a_1 <= ... <= a_K (integers >= 0) with sum a_i = N
// such that every a_i / N is a terminating decimal in base B, minimising
// a_K - a_1.
//
// a/N terminates in base B iff the reduced denominator of a/N has all its
// prime factors among those of B. Write N = u * w where u collects, for
// each prime p dividing B, the full p-part of N (u = prod p^{v_p(N)}), so
// w is coprime to B. Then a/N terminates iff w | a: the w-part of the
// denominator can only be cancelled by a factor w in the numerator.
// Hence a_i = w * b_i with sum b_i = u, and we must spread u over K
// non-decreasing integers as evenly as possible: b_i = floor(u/K) for the
// first K - (u mod K) entries and ceil(u/K) for the rest, giving range 0
// if K | u and w otherwise, which is clearly optimal.
//
// Only the distinct prime factors of B are needed; B <= 10^18 is factored
// with deterministic Miller-Rabin (64-bit) + Pollard's rho.

#include <bits/stdc++.h>
using namespace std;

using u64 = unsigned long long;
using u128 = __uint128_t;

static u64 mulmod(u64 a, u64 b, u64 mod) {
    return (u128)a * b % mod;
}

static u64 powmod(u64 a, u64 d, u64 mod) {
    u64 r = 1;
    while (d) {
        if (d & 1) r = mulmod(r, a, mod);
        a = mulmod(a, a, mod);
        d >>= 1;
    }
    return r;
}

// Deterministic Miller-Rabin for 64-bit integers.
static bool isPrime(u64 n) {
    if (n < 2) return false;
    for (u64 p : {2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL, 17ULL, 19ULL, 23ULL,
                  29ULL, 31ULL, 37ULL}) {
        if (n % p == 0) return n == p;
    }
    u64 d = n - 1, s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    // Bases valid for all n < 2^64.
    for (u64 a : {2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL, 9780504ULL,
                  1795265022ULL}) {
        if (a % n == 0) continue;
        u64 x = powmod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (u64 r = 1; r < s; ++r) {
            x = mulmod(x, x, n);
            if (x == n - 1) { composite = false; break; }
        }
        if (composite) return false;
    }
    return true;
}

static mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

static u64 pollard(u64 n) {
    if (n % 2ULL == 0ULL) return 2ULL;
    if (n % 3ULL == 0ULL) return 3ULL;
    u64 c = uniform_int_distribution<u64>(1, n - 1)(rng);
    u64 x = uniform_int_distribution<u64>(0, n - 1)(rng);
    u64 y = x, d = 1;
    auto f = [&](u64 v) { return (mulmod(v, v, n) + c) % n; };
    while (d == 1) {
        x = f(x);
        y = f(f(y));
        d = std::gcd<u64>(x > y ? x - y : y - x, n);
    }
    if (d == n) return pollard(n);
    return d;
}

static void factorRec(u64 n, vector<u64> &out) {
    if (n == 1) return;
    if (isPrime(n)) { out.push_back(n); return; }
    u64 d = pollard(n);
    factorRec(d, out);
    factorRec(n / d, out);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long K;
    u64 N, B;
    if (!(cin >> K >> N >> B)) return 0;

    // Distinct prime factors of B.
    vector<u64> fac;
    factorRec(B, fac);
    sort(fac.begin(), fac.end());
    fac.erase(unique(fac.begin(), fac.end()), fac.end());

    // Remove from N every prime factor that divides B; the rest is w.
    u64 w = N;
    for (u64 p : fac) {
        while (w % p == 0) w /= p;
    }
    u64 u = N / w;  // the B-part of N

    u64 q = u / (u64)K;
    u64 r = u % (u64)K;
    for (long long i = 0; i < K; ++i) {
        u64 b = (i < K - (long long)r) ? q : q + 1;
        u64 a = (u64)((u128)w * b);  // = w * b <= N, fits in 64 bits
        if (i) cout << ' ';
        cout << a;
    }
    cout << '\n';
    return 0;
}
