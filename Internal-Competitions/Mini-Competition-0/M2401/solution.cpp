// M2401 Amicable Numbers
// s(n) = sum of proper divisors = sigma(n) - n.  N, M up to
// 1e18, so factor with deterministic Miller-Rabin for
// 64-bit integers plus Pollard's rho, then compute sigma
// from the factorisation.  Amicable iff N != M,
// s(N) == M and s(M) == N.
#include <bits/stdc++.h>
using namespace std;
using u64 = unsigned long long;
using u128 = __uint128_t;

u64 mulmod(u64 a, u64 b, u64 mod) { return (u128)a * b % mod; }
u64 powmod(u64 a, u64 d, u64 mod) {
    u64 r = 1;
    while (d) { if (d & 1) r = mulmod(r, a, mod); a = mulmod(a, a, mod); d >>= 1; }
    return r;
}
bool isPrime(u64 n) {
    if (n < 2) return false;
    for (u64 p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37})
        if (n % p == 0) return n == p;
    u64 d = n - 1, s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    // deterministic for 64-bit
    for (u64 a : {2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL, 9780504ULL, 1795265022ULL}) {
        if (a % n == 0) continue;
        u64 x = powmod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (u64 r = 1; r < s; r++) { x = mulmod(x, x, n); if (x == n - 1) { comp = false; break; } }
        if (comp) return false;
    }
    return true;
}
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
u64 pollard(u64 n) {
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;
    u64 c = uniform_int_distribution<u64>(1, n - 1)(rng);
    u64 x = uniform_int_distribution<u64>(0, n - 1)(rng);
    u64 y = x, d = 1;
    auto f = [&](u64 v) { return (mulmod(v, v, n) + c) % n; };
    while (d == 1) {
        x = f(x);
        y = f(f(y));
        d = std::gcd(x > y ? x - y : y - x, n);
    }
    if (d == n) return pollard(n);
    return d;
}
void factorRec(u64 n, map<u64, int>& fac) {
    if (n == 1) return;
    if (isPrime(n)) { fac[n]++; return; }
    u64 d = pollard(n);
    factorRec(d, fac);
    factorRec(n / d, fac);
}
u128 sigma(u64 n) {
    if (n == 0) return 0;
    map<u64, int> fac;
    factorRec(n, fac);
    u128 res = 1;
    for (auto& [p, e] : fac) {
        u128 term = 1, pw = 1;
        for (int i = 0; i < e; i++) { pw *= p; term += pw; }
        res *= term;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    unsigned long long N, M;
    if (!(cin >> N >> M)) return 0;
    bool ok = false;
    if (N != M && N >= 1 && M >= 1) {
        u128 sN = sigma(N) - N;
        u128 sM = sigma(M) - M;
        ok = (sN == M) && (sM == N);
    }
    cout << (ok ? "LOVE\n" : "SAD\n");
    return 0;
}
