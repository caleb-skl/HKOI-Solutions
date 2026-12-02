// M1423 Magic Prime
// f(s) = (# magical prime factors of s) - (# non-magical ones), with
// multiplicity; the non-magical primes are exactly the given list b.
// An operation picks a prefix [1..r] and divides it by its gcd.
// For a set S of radii used (each radius is useful at most once, and
// the result depends only on the set), processing radii in decreasing
// order shows that a_i finally loses, for each prime p, exactly
// mu_{R(i)}(p) factors, where mu_r(p) is the exponent of p in the
// prefix gcd G_r = gcd(a_1..a_r) and R(i) is the smallest used radius
// >= i. Hence the total gain over the initial magic value F0 is
//   sum_i A_{R(i)},  with A_r = sum_p (-sign(p)) mu_r(p) = -f(G_r).
// Positions split into blocks (r_{t-1}, r_t] contributing A_{r_t} each,
// plus an uncovered tail contributing 0, so the best gain is the DP
//   dp[r] = A_r * r + max_{prev < r} (dp[prev] - A_r * prev), dp[0] = 0,
// and the answer is F0 + max(0, max_r dp[r]).
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    unordered_set<int> nonMagic;
    nonMagic.reserve(m * 2);
    for (int i = 0; i < m; i++) {
        int b;
        cin >> b;
        nonMagic.insert(b);
    }
    // primes up to sqrt(1e9) by sieve
    const int LIM = 31623;
    vector<int> primes;
    vector<bool> isComp(LIM + 1, false);
    for (int i = 2; i <= LIM; i++) {
        if (!isComp[i]) {
            primes.push_back(i);
            if ((ll)i * i <= LIM)
                for (int j = i * i; j <= LIM; j += i) isComp[j] = true;
        }
    }
    auto fval = [&](int s) -> ll {
        ll res = 0;
        int x = s;
        for (int p : primes) {
            if ((ll)p * p > x) break;
            while (x % p == 0) {
                res += nonMagic.count(p) ? -1 : 1;
                x /= p;
            }
        }
        if (x > 1) res += nonMagic.count(x) ? -1 : 1;
        return res;
    };
    ll F0 = 0;
    for (int i = 1; i <= n; i++) F0 += fval(a[i]);
    vector<ll> A(n + 1, 0);
    int g = 0;
    for (int r = 1; r <= n; r++) {
        g = std::gcd(g, a[r]);
        A[r] = -fval(g);
    }
    vector<ll> dp(n + 1, LLONG_MIN / 4);
    dp[0] = 0;
    ll best = 0;
    for (int r = 1; r <= n; r++) {
        ll mx = LLONG_MIN / 4;
        for (int prev = 0; prev < r; prev++) {
            mx = max(mx, dp[prev] - A[r] * prev);
        }
        dp[r] = A[r] * r + mx;
        best = max(best, dp[r]);
    }
    cout << F0 + max(0LL, best) << "\n";
    return 0;
}
