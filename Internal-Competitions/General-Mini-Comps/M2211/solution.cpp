// M2211 Irreducible Fractions
//
// The irreducible fractions in [0, 1] with denominator at most N are
// the Farey sequence of order N; we need its M-th term (1-indexed,
// starting with 0/1) without enumerating it — for N = 5*10^5 there
// are 1 + sum_{b<=N} phi(b) ≈ 7.6*10^10 terms.
//
// Counting: the number of Farey fractions <= u/v is
//     1 + sum_{d=1}^{N} mu(d) * F(floor(N/d)),
//     F(K) = sum_{k=1}^{K} floor(k*u/v),
// by Möbius inversion of the condition gcd(a, b) = 1 (the leading 1
// counts 0/1). F is an AtCoder-style floor_sum in O(log). Grouping
// the O(sqrt N) distinct values of floor(N/d), with Mertens prefix
// sums of mu supplying the group weights, makes one count cost
// O(sqrt N log).
//
// Two distinct Farey fractions differ by |ad - bc|/(bd) >= 1/N^2, so
// on the grid of multiples of 1/N^2 the M-th fraction is the unique
// Farey fraction in ((s-1)/N^2, s/N^2], where s is the least integer
// with count(s/N^2) >= M; binary search finds s. The fraction is
// then recovered directly: for each denominator b <= N take the
// largest a <= b*s/N^2 with gcd(a, b) = 1 and keep the largest a/b
// (cross-multiplied in __int128) — for the true denominator this
// gives the fraction itself, and every other candidate is smaller.
#include <bits/stdc++.h>
using namespace std;

using int64 = long long;
using i128 = __int128_t;

// sum_{0 <= i < n} floor((a*i + b) / m); result fits in int64 here.
int64 floor_sum(int64 n, int64 m, int64 a, int64 b) {
    i128 ans = 0;
    while (true) {
        if (a >= m) {
            ans += (i128)(n - 1) * n / 2 * (a / m);
            a %= m;
        }
        if (b >= m) {
            ans += (i128)n * (b / m);
            b %= m;
        }
        i128 y_max = (i128)a * n + b;
        if (y_max < m) break;
        n = (int64)(y_max / m);
        b = (int64)(y_max % m);
        swap(m, a);
    }
    return (int64)ans;
}

int64 N, NN;              // order, and N^2 (the grid denominator)
vector<int> mertens;      // mertens[i] = mu(1) + ... + mu(i)

// Number of Farey fractions <= s / NN.
int64 count_farey(int64 s) {
    i128 total = 1;  // 0/1
    for (int64 d = 1; d <= N; ) {
        int64 K = N / d;
        int64 d2 = N / K;  // last d with the same floor(N/d) = K
        int64 mu_sum = mertens[d2] - mertens[d - 1];
        if (mu_sum != 0) {
            // F(K) = sum_{k=1}^{K} floor(k*s / NN)
            total += (i128)mu_sum * floor_sum(K + 1, NN, s, 0);
        }
        d = d2 + 1;
    }
    return (int64)total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int64 M;
    if (!(cin >> N >> M)) return 0;
    NN = N * N;

    // Möbius function up to N by a linear sieve, then prefix sums.
    vector<int> mu(N + 1, 0), primes;
    vector<int> is_composite(N + 1, 0);
    mu[1] = 1;
    for (int64 i = 2; i <= N; i++) {
        if (!is_composite[i]) { primes.push_back((int)i); mu[i] = -1; }
        for (int p : primes) {
            int64 v = i * p;
            if (v > N) break;
            is_composite[v] = 1;
            if (i % p == 0) { mu[v] = 0; break; }
            mu[v] = -mu[i];
        }
    }
    mertens.assign(N + 1, 0);
    for (int64 i = 1; i <= N; i++) mertens[i] = mertens[i - 1] + mu[i];

    // Least s with count_farey(s) >= M (s = 0 exactly when M = 1).
    int64 lo = 0, hi = NN;
    while (lo < hi) {
        int64 mid = lo + (hi - lo) / 2;
        if (count_farey(mid) >= M) hi = mid;
        else lo = mid + 1;
    }
    int64 s = lo;

    // Recover the fraction: best candidate a/b over all denominators.
    int64 best_p = 0, best_q = 1;  // 0/1
    for (int64 b = 1; b <= N; b++) {
        int64 a = (int64)((i128)b * s / NN);
        while (a > 0 && std::gcd(a, b) != 1) a--;
        if (a == 0) continue;  // equals the current best 0/1 at most
        if ((i128)a * best_q > (i128)best_p * b) {
            best_p = a;
            best_q = b;
        }
    }
    cout << best_p << '/' << best_q << '\n';
    return 0;
}
