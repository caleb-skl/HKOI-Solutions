// M1731 Mock Quizzes
// Answer sum_{r=0}^k C(n, r) mod 1e9+7 for up to 1e5 queries
// with n up to 1e5. For fixed k, S(n, k) = 2 * S(n-1, k) -
// C(n-1, k). Precompute factorials (O(1) binomials), powers of
// 2, and full prefix-sum rows S(n0, .) at anchor rows n0 that
// are multiples of B = 316 (O(N^2 / B) time and memory). A
// query unrolls the recurrence at most B steps from its
// anchor: S(n, k) = 2^d S(n0, k) - sum_{i=0}^{d-1} 2^i
// C(n-1-i, k), where S(n0, k) = 2^{n0} when k >= n0.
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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int Q;
    if (!(cin >> Q)) return 0;
    vector<int> ns(Q), ks(Q);
    int NMAX = 0;
    for (int i = 0; i < Q; i++) {
        cin >> ns[i] >> ks[i];
        NMAX = max(NMAX, ns[i]);
    }
    vector<long long> fact(NMAX + 1), invFact(NMAX + 1), pow2(NMAX + 1);
    fact[0] = 1;
    for (int i = 1; i <= NMAX; i++) fact[i] = fact[i - 1] * i % MOD;
    invFact[NMAX] = modpow(fact[NMAX], MOD - 2);
    for (int i = NMAX; i > 0; i--) invFact[i - 1] = invFact[i] * i % MOD;
    pow2[0] = 1;
    for (int i = 1; i <= NMAX; i++) pow2[i] = pow2[i - 1] * 2 % MOD;
    vector<long long> invInt(NMAX + 2);
    invInt[1] = 1;
    for (int i = 2; i <= NMAX + 1; i++) invInt[i] = MOD - MOD / i * invInt[MOD % i] % MOD;
    auto C = [&](int n, int k) -> long long {
        if (k < 0 || k > n || n < 0) return 0;
        return fact[n] * invFact[k] % MOD * invFact[n - k] % MOD;
    };
    const int B = 316;
    int anchors = NMAX / B + 1;
    vector<vector<int>> anchorRows(anchors);
    for (int a = 0; a < anchors; a++) {
        int n0 = a * B;
        if (n0 > NMAX) break;
        anchorRows[a].assign(n0 + 1, 0);
        long long comb = 1, sum = 0;
        for (int r = 0; r <= n0; r++) {
            sum += comb;
            if (sum >= MOD) sum -= MOD;
            anchorRows[a][r] = (int)sum;
            comb = comb * (n0 - r) % MOD * invInt[r + 1] % MOD;
        }
    }
    for (int i = 0; i < Q; i++) {
        int n = ns[i], k = ks[i];
        int a = n / B;
        int n0 = a * B;
        int d = n - n0;
        long long base = (k >= n0) ? pow2[n0] : anchorRows[a][k];
        long long ans = pow2[d] * base % MOD;
        for (int j = 0; j < d; j++) {
            ans = (ans - pow2[j] * C(n - 1 - j, k) % MOD + MOD) % MOD;
        }
        cout << ans << "\n";
    }
    return 0;
}
