// M1741 Fill in the Bag
// Count sequences (order matters, kinds are distinguished,
// unlimited repetitions, the empty sequence allowed) whose total
// weight is at most K, modulo 1e9+7.  (The statement's wording
// does not say "<= K" explicitly; the samples pin it down.)
// f[0] = 1, f[s] = sum_w c[w] * f[s - w], where c[w] is the
// number of kinds of weight w; the answer is S_K = sum_{s<=K} f[s].
// K can be as large as 1e9 (Sample 3), so for large K the prefix
// sums are computed by linear-recurrence exponentiation
// (Kitamasa): S satisfies an order-(W+1) recurrence, where W is
// the largest relevant weight,
//   S_s = S_{s-1} + sum_w c[w] * (S_{s-w} - S_{s-w-1}),
// with initial values from the DP.  For small K the DP is used
// directly.
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;

long long modpow2(long long a) { return a % MOD; }

// multiply polynomials a, b of degree < L, reducing degrees >= L
// with the recurrence x^L = sum_{i=1..L} rec[i-1] * x^{L-i},
// i.e. S_n = sum_{i=1..L} rec[i-1] * S_{n-i}.
static vector<long long> combinePoly(const vector<long long>& a,
                                     const vector<long long>& b,
                                     const vector<long long>& rec) {
    int L = (int)rec.size();
    vector<long long> tmp(2 * L, 0);
    for (int i = 0; i < L; i++) if (a[i])
        for (int j = 0; j < L; j++) if (b[j]) {
            tmp[i + j] = (tmp[i + j] + a[i] * b[j]) % MOD;
        }
    for (int i = 2 * L - 2; i >= L; i--) {
        if (tmp[i] == 0) continue;
        long long coef = tmp[i];
        for (int j = 1; j <= L; j++) {
            tmp[i - j] = (tmp[i - j] + coef * rec[j - 1]) % MOD;
        }
    }
    tmp.resize(L);
    return tmp;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long K;
    if (!(cin >> N >> K)) return 0;
    vector<long long> cfull;
    long long Wll = 0;
    vector<long long> weights(N);
    long long maxW = 0;
    for (int i = 0; i < N; i++) {
        cin >> weights[i];
        maxW = max(maxW, weights[i]);
    }
    long long Weff = min(maxW, K);
    if (Weff == 0) { // no item fits: only the empty sequence
        cout << 1 << "\n";
        return 0;
    }
    int W = (int)Weff;
    vector<long long> c(W + 1, 0);
    for (long long w : weights) {
        if (w >= 1 && w <= Weff) c[(size_t)w] = (c[(size_t)w] + 1) % MOD;
    }
    vector<int> ws;
    for (int w = 1; w <= W; w++) if (c[w]) ws.push_back(w);

    const long long DP_LIMIT = 5000000LL;
    if (K <= DP_LIMIT) {
        vector<int> f((size_t)K + 1, 0);
        f[0] = 1;
        long long ans = 1;
        for (long long s = 1; s <= K; s++) {
            long long cur = 0;
            for (int w : ws) {
                if (w > s) break;
                cur += c[w] * f[(size_t)(s - w)] % MOD;
                if (cur >= (1LL << 60)) cur %= MOD;
            }
            f[(size_t)s] = int(cur % MOD);
            ans += f[(size_t)s];
            if (ans >= MOD) ans -= MOD;
        }
        cout << ans % MOD << "\n";
        return 0;
    }
    // Large K: initial f[0..W], S[0..W] by DP (W < K here).
    int L = W + 1; // recurrence order for S
    vector<long long> S(L, 0);
    {
        vector<long long> f(W + 1, 0);
        f[0] = 1;
        S[0] = 1;
        for (int s = 1; s <= W; s++) {
            long long cur = 0;
            for (int w : ws) {
                if (w > s) break;
                cur = (cur + c[w] * f[s - w]) % MOD;
            }
            f[s] = cur;
            S[s] = (S[s - 1] + cur) % MOD;
        }
    }
    if (K <= W) { // cannot happen (K > DP_LIMIT >= W unless W huge)
        cout << S[(size_t)K] << "\n";
        return 0;
    }
    // Recurrence for S: S_s = (1 + c1) S_{s-1}
    //   + sum_{w=2..W} (c_w - c_{w-1}) S_{s-w}  -  c_W S_{s-W-1}
    vector<long long> rec(L, 0);
    auto C = [&](int w) -> long long { return (w >= 1 && w <= W) ? c[w] : 0; };
    rec[0] = (1 + C(1)) % MOD;                       // S_{s-1}
    for (int i = 2; i <= W; i++) rec[i - 1] = (C(i) - C(i - 1)) % MOD; // S_{s-i}
    rec[W] = (MOD - C(W)) % MOD;                     // S_{s-W-1}
    for (auto& x : rec) x = (x % MOD + MOD) % MOD;
    // Kitamasa: coefficients of x^K in the quotient ring
    vector<long long> res(L, 0), base(L, 0);
    res[0] = 1;
    if (L > 1) base[1] = 1; else base[0] = rec[0];
    long long e = K;
    while (e) {
        if (e & 1) res = combinePoly(res, base, rec);
        e >>= 1;
        if (e) base = combinePoly(base, base, rec);
    }
    long long ans = 0;
    for (int i = 0; i < L; i++) ans = (ans + res[i] * S[i]) % MOD;
    cout << ans << "\n";
    return 0;
}
