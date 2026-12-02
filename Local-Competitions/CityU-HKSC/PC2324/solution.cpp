#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// PC2324: permutations of [1..N] with exactly K good pairs
// (adjacent positions with a_{i+1} - a_i = 1).
// Inclusion-exclusion over the N-1 bonds between
// consecutive values: choosing a set of j bonds and
// forcing them all to appear merges the values into
// N-j blocks, giving C(N-1, j) (N-j)! incidences; the
// exactly-K count is
//   sum_{j=K}^{N-1} (-1)^{j-K} C(j, K) C(N-1, j) (N-j)!.
// Since P > N and P is prime, all factorials up to N are
// invertible modulo P.

ll modpow(ll a, ll e, ll mod) {
    ll r = 1;
    while (e) {
        if (e & 1) r = r * a % mod;
        a = a * a % mod;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll N, K, P;
    if (!(cin >> N >> K >> P)) return 0;
    if (P == 1) { cout << 0 << "\n"; return 0; }
    vector<ll> fact(N + 1), invFact(N + 1);
    fact[0] = 1;
    for (ll i = 1; i <= N; i++) fact[i] = fact[i - 1] * i % P;
    invFact[N] = modpow(fact[N], P - 2, P);
    for (ll i = N; i >= 1; i--) invFact[i - 1] = invFact[i] * i % P;
    auto C = [&](ll n, ll k) -> ll {
        if (k < 0 || k > n) return 0;
        return fact[n] * invFact[k] % P * invFact[n - k] % P;
    };
    ll ans = 0;
    for (ll j = K; j <= N - 1; j++) {
        ll term = C(j, K) * C(N - 1, j) % P * fact[N - j] % P;
        if ((j - K) & 1) ans = (ans - term + P) % P;
        else ans = (ans + term) % P;
    }
    cout << ans % P << "\n";
    return 0;
}
