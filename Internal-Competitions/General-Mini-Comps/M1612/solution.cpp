// M1612 Buying Candies
// Buy at most M pieces ($1 each); the j-th piece of type i
// gives v_i - d_i*(j-1) happiness.  Marginals within a type
// decrease linearly, so the greedy "always take the best
// remaining marginal" is optimal.  Equivalent threshold form:
// take every piece with marginal > T, plus some pieces with
// marginal == T.  Binary search the smallest T >= 0 whose
// count of pieces with marginal > T is <= M (types with
// d_i = 0 and v_i > T have infinitely many such pieces, which
// forces T up past their v_i).  Sums use __int128 internally.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long M;
    if (!(cin >> N >> M)) return 0;
    vector<long long> v(N), d(N);
    for (int i = 0; i < N; i++) cin >> v[i];
    for (int i = 0; i < N; i++) cin >> d[i];
    const __int128 INF128 = (__int128)4e36;
    // count of pieces with marginal > T, and their total happiness
    auto probe = [&](long long T, __int128& cnt, __int128& sum) {
        cnt = 0;
        sum = 0;
        for (int i = 0; i < N; i++) {
            if (v[i] <= T) continue;
            if (d[i] == 0) {
                cnt = INF128; // infinitely many pieces above T
                sum = INF128;
                return;
            }
            // pieces j=1..c with v - d*(j-1) > T  =>  j-1 < (v-T)/d
            long long c = (v[i] - T - 1) / d[i] + 1;
            cnt += c;
            sum += (__int128)c * v[i] - (__int128)d[i] * c * (c - 1) / 2;
            if (cnt > (__int128)4e18) { /* keep counting sum off; cap */ }
        }
    };
    __int128 cnt0, sum0;
    probe(0, cnt0, sum0);
    __int128 answer;
    if (cnt0 <= M) {
        answer = sum0; // buy every positive piece (zero pieces add nothing)
    } else {
        long long lo = 0, hi = 1000000000LL; // C(hi) = 0 <= M
        while (lo < hi) {
            long long mid = lo + (hi - lo) / 2;
            __int128 c, s;
            probe(mid, c, s);
            if (c <= M) hi = mid; else lo = mid + 1;
        }
        long long T = lo;
        __int128 c, s;
        probe(T, c, s);
        // fill the remaining budget with pieces of marginal exactly T
        answer = s + (__int128)(M - (long long)c) * T;
    }
    long long out = (long long)answer; // fits in 64 bits (<= ~1e18)
    cout << out << "\n";
    return 0;
}
