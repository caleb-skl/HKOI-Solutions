// M1922 Arduous Arbitrary Array Arithmetic
//
// For every subarray of P of length at least 2, let M1 and M2 be its
// largest and second largest values. Given weights h[len], compute
//     sum over subarrays of M1 * M2 * h[length]   (mod 1e9+7).
//
// Every subarray has a unique pair of positions holding its top two
// values, so we sum over pairs (i, j), i < j, instead. Write
// m = min(P[i], P[j]). The pair is the top two of some subarray iff
// every element strictly between i and j is < m. Such pairs are found
// by activating positions in decreasing order of P: when position p
// is activated, the active set is exactly the positions with value
// > P[p], and the nearest active position on each side of p forms a
// valid pair with p (any farther active position has a nearer active
// one in between, whose value exceeds m). Each activation creates at
// most two pairs, so there are O(N) pairs.
//
// For a valid pair, let L be the nearest position < i with value > m
// (0 if none) and R the nearest position > j with value > m (N+1 if
// none). Both are read off the active set at the moment the pair is
// formed. The subarrays whose top two are exactly this pair are those
// with l in (L, i] and r in [j, R): A = i - L choices for l and
// B = R - j choices for r. With d = j - i + 1 the length is d + a + b
// for a in [0, A), b in [0, B), so the pair contributes
// P[i] * P[j] * sum_{a,b} h[d + a + b]. The inner sum has triangular
// weights w(s) = #{(a, b) : a + b = s} (rising s+1, plateau
// min(A, B), falling A+B-1-s) and is evaluated in O(1) from prefix
// sums of h[t] and t*h[t].
//
// Total complexity O(N log N), worst case (no randomness needed).

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;
    vector<long long> P(N + 2, 0);
    for (int i = 1; i <= N; ++i) cin >> P[i];
    vector<long long> h(N + 2, 0);
    for (int len = 2; len <= N; ++len) cin >> h[len];

    // Prefix sums of h[t] and t*h[t].
    vector<long long> H0(N + 2, 0), H1(N + 2, 0);
    for (int t = 1; t <= N; ++t) {
        H0[t] = H0[t - 1] + h[t];
        H1[t] = H1[t - 1] + (long long)t * h[t];
    }
    auto rangeH = [&](int t0, int t1, long long &sumH, long long &sumTH) {
        // Sum of h[t] and t*h[t] over t in [t0, t1] (assumed inside [1, N]).
        sumH = H0[t1] - H0[t0 - 1];
        sumTH = H1[t1] - H1[t0 - 1];
    };

    // W(A, B, d) = sum_{a in [0,A), b in [0,B)} h[d + a + b], exact (<= ~1e13).
    auto pairWeight = [&](long long A, long long B, long long d) -> long long {
        long long lo = min(A, B), hi = max(A, B);
        long long smax = A + B - 2;
        __int128 total = 0;
        // Sum over s in [s0, s1] of (alpha + beta*s) * h[d + s].
        auto segment = [&](long long s0, long long s1, long long alpha, long long beta) {
            if (s0 > s1) return;
            int t0 = (int)(d + s0), t1 = (int)(d + s1);
            long long sumH, sumTH;
            rangeH(t0, t1, sumH, sumTH);
            // alpha + beta*s = (alpha - beta*d) + beta*t for t = d + s.
            total += (__int128)(alpha - beta * d) * sumH + (__int128)beta * sumTH;
        };
        segment(0, lo - 1, 1, 1);            // w(s) = s + 1
        segment(lo, hi - 1, lo, 0);          // w(s) = lo
        segment(hi, smax, A + B - 1, -1);    // w(s) = A + B - 1 - s
        return (long long)total;
    };

    vector<int> pos(N + 1, 0);
    for (int i = 1; i <= N; ++i) pos[(int)P[i]] = i;

    set<int> active;  // positions with value greater than the current one
    long long answer = 0;

    auto addPair = [&](int i, int j, int L, int R) {
        long long A = (long long)i - L;
        long long B = (long long)R - j;
        long long d = (long long)j - i + 1;
        long long W = pairWeight(A, B, d);
        long long contrib = (P[i] % MOD) * (P[j] % MOD) % MOD;
        contrib = contrib * (W % MOD) % MOD;
        answer += contrib;
        if (answer >= (1LL << 62)) answer %= MOD;
    };

    for (int value = N; value >= 1; --value) {
        int p = pos[value];
        auto it = active.lower_bound(p);
        int b = (it == active.end() ? 0 : *it);          // nearest active right
        int a = 0;                                        // nearest active left
        if (it != active.begin()) { auto it2 = it; --it2; a = *it2; }
        if (a) {
            auto ita = active.find(a);
            int aa = 0;
            if (ita != active.begin()) { auto it2 = ita; --it2; aa = *it2; }
            int L = aa;                    // 0 if none
            int R = b ? b : N + 1;
            addPair(a, p, L, R);
        }
        if (b) {
            auto itb = active.find(b);
            auto itn = next(itb);
            int bb = (itn == active.end() ? 0 : *itn);
            int L = a;                     // 0 if none
            int R = bb ? bb : N + 1;
            addPair(p, b, L, R);
        }
        active.insert(p);
    }

    cout << answer % MOD << "\n";
    return 0;
}
