// M2133 Decoding Fibonacci
//
// F_1 = F_2 = 1, extended to all integers by F_{n-2} = F_n - F_{n-1}.
// Given pairs (a_i, b_i), find the shortest list c_1 >= ... >= c_M with
//     sum_j F_{k+c_j} = sum_i a_i F_{k+b_i}   for all k,
// breaking ties by taking the lexicographically largest such list.
//
// With phi the golden ratio, phi^c = F_c * phi + F_{c-1} for every integer c,
// and F_{k+b} = F_b * F_{k+1} + F_{b-1} * F_k, so the identity for all k is
// equivalent to the single equation in Z[phi]
//     sum_j phi^{c_j} = A := sum_i a_i phi^{b_i}.
// From phi^2 = phi + 1 we get the value-preserving rewrite rules
//     merge:  phi^{c-1} + phi^{c-2} = phi^c          (count - 1)
//     pair:   2 phi^c = phi^{c+1} + phi^{c-2}        (count unchanged)
//     split:  the reverse of merge                   (count + 1)
//
// The answer is the Bergman form of A: the unique representation with all
// digits 0/1 and no two consecutive exponents.
//   * It is count-minimal: merges and pair moves never increase the count
//     and transform any representation into the Bergman form (both strictly
//     decrease the potential sum_c d_c * rho^c for any rho in (1, phi)).
//   * It is lexicographically largest among minimal representations: a
//     minimal one has no two exponents differing by 1 (else a merge would
//     shrink it), and a lex-largest minimal one has no repeated exponent
//     (else the pair rule replaces c, c by c+1, c-2, which is lex larger);
//     hence it has digits 0/1 with no consecutive exponents, and such a
//     representation is unique.
//
// Algorithm:
//   1. Each coefficient a_i is expanded into its Bergman form (as an
//      integer) by exact greedy in Z[phi]: repeatedly subtract the largest
//      phi^c <= remainder, comparing exactly via the sign test for
//      x*phi + y below. Shifting by b_i and summing gives a digit string
//      with modest digits (<= ~100) and total count <= ~30 per input pair.
//      (Normalising the raw digit a_i directly is NOT done: the pair rule
//      then has to chew through up to 10^9 units of count and the number
//      of bulk steps explodes combinatorially.)
//   2. The summed digit string is normalised by a worklist applying the
//      merge/pair rules in bulk. Positions split into clusters (input
//      positions padded by PAD and merged when they overlap); inside a
//      cluster a dense array is used. Cascades stay local: every occupied
//      position c satisfies phi^c <= A, so c <= max b_i + log_phi(sum a_i)
//      < max b_i + 63, and the conjugate embedding gives the symmetric
//      bound below min b_i; PAD = 250 is ample.

#include <bits/stdc++.h>
using namespace std;

using int64 = long long;
static const int64 PAD = 250;

static int64 g_processCalls = 0;  // diagnostic counter (used by tests)

// Sign of x*phi + y for integers x, y (phi = (1+sqrt5)/2). Exact:
// x*phi + y > 0  <=>  (x + 2y) + x*sqrt5 > 0.
static int signPhi(int64 x, int64 y) {
    if (x == 0) return (y > 0) - (y < 0);
    __int128 T = (__int128)x + 2 * (__int128)y;
    __int128 fiveX2 = (__int128)5 * x * x;
    if (x > 0) {
        if (T >= 0) return 1;
        return fiveX2 > T * T ? 1 : -1;  // x*sqrt5 > -T ?
    }
    // x < 0: need T > |x|*sqrt5
    if (T <= 0) return -1;
    return T * T > fiveX2 ? 1 : -1;
}

// Fibonacci numbers F_n for |n| <= 92 (F_0 = 0, F_1 = 1) in a table indexed
// by n + OFF. F_{-n} = (-1)^{n+1} F_n. (F_92 < 2^63 < F_93, hence the cap.)
static const int FOFF = 92;
static int64 Ftab[2 * FOFF + 1];
static struct FInit {
    FInit() {
        int64 a = 0, b = 1;
        for (int n = 0; n <= FOFF; ++n) {
            Ftab[n + FOFF] = a;
            int64 t = a + b; a = b; b = t;
        }
        for (int n = 1; n <= FOFF; ++n)
            Ftab[-n + FOFF] = (n % 2 == 1) ? Ftab[n + FOFF] : -Ftab[n + FOFF];
    }
} fInit;
static inline int64 Fib(int n) { return Ftab[n + FOFF]; }

// Bergman form of a positive integer d (1 <= d <= 10^9, works far beyond):
// returns the relative exponents, ascending. Exact greedy in Z[phi].
static vector<int> bergmanOfInt(int64 d) {
    vector<int> pos;
    int64 u = 0, v = d;  // remainder = u*phi + v
    for (int c = 60; c >= -90 && (u != 0 || v != 0); --c) {
        int64 fc = Fib(c), fcm1 = Fib(c - 1);
        // remainder >= phi^c ?
        if (signPhi(u - fc, v - fcm1) >= 0) {
            pos.push_back(c);
            u -= fc;
            v -= fcm1;
        }
    }
    return pos;  // remainder is exactly 0 here for valid d
}

// Digit array over absolute positions [lo, lo + d.size()).
struct Digits {
    int64 lo = 0;
    vector<int64> d;
    int64 get(int64 p) const {
        int64 i = p - lo;
        if (i < 0 || i >= (int64)d.size()) return 0;
        return d[(size_t)i];
    }
    void add(int64 p, int64 delta) {
        int64 i = p - lo;
        if (i < 0) {
            int64 grow = -i + 1024;
            d.insert(d.begin(), (size_t)grow, 0);
            lo -= grow;
            i += grow;
        } else if (i >= (int64)d.size()) {
            int64 grow = i - (int64)d.size() + 1024;
            d.insert(d.end(), (size_t)grow, 0);
        }
        d[(size_t)(p - lo)] += delta;
    }
};

// Input: pairs (b_i, a_i). Output: the c_j in non-increasing order.
static vector<int64> decode(vector<pair<int64, int64>> in) {
    sort(in.begin(), in.end());
    // Expand every coefficient into Bergman digits, shifted by b_i.
    vector<pair<int64, int64>> seeds;  // (position, +1) digit contributions
    for (auto& pr : in) {
        vector<int> rel = bergmanOfInt(pr.second);
        for (int r : rel) seeds.emplace_back(pr.first + r, 1);
    }
    sort(seeds.begin(), seeds.end());

    vector<int64> result;  // collected ascending per cluster, fixed at the end
    size_t idx = 0;
    vector<int64> anchors;  // distinct input b_i, for clustering
    for (auto& pr : in) anchors.push_back(pr.first);
    size_t aidx = 0;
    while (aidx < anchors.size()) {
        int64 cLo = anchors[aidx] - PAD;
        int64 cHi = anchors[aidx] + PAD;
        size_t j = aidx;
        while (j + 1 < anchors.size() && anchors[j + 1] - PAD <= cHi) {
            ++j;
            cHi = max(cHi, anchors[j] + PAD);
        }
        Digits nz;
        nz.lo = cLo - 4;
        nz.d.assign((size_t)(cHi - cLo + 9), 0);
        deque<int64> q;
        // add this cluster's seed digits
        while (idx < seeds.size() && seeds[idx].first <= cHi + 4) {
            int64 p = seeds[idx].first;
            nz.add(p, 1);
            for (int64 dp = -2; dp <= 2; ++dp) q.push_back(p + dp);
            ++idx;
        }
        while (!q.empty()) {
            int64 p = q.front();
            q.pop_front();
            ++g_processCalls;
            bool changed = false;
            int64 dp = nz.get(p);
            if (dp >= 2) {  // pair rule, in bulk
                int64 t = dp / 2;
                nz.add(p, -2 * t);
                nz.add(p + 1, t);
                nz.add(p - 2, t);
                dp -= 2 * t;
                changed = true;
            }
            if (dp >= 1) {  // merge pair (p-1, p) into p+1, in bulk
                int64 dm = nz.get(p - 1);
                if (dm >= 1) {
                    int64 t = min(dp, dm);
                    nz.add(p - 1, -t);
                    nz.add(p, -t);
                    nz.add(p + 1, t);
                    dp -= t;
                    changed = true;
                }
            }
            if (dp >= 1) {  // merge pair (p, p+1) into p+2, in bulk
                int64 dq = nz.get(p + 1);
                if (dq >= 1) {
                    int64 t = min(dp, dq);
                    nz.add(p, -t);
                    nz.add(p + 1, -t);
                    nz.add(p + 2, t);
                    dp -= t;
                    changed = true;
                }
            }
            if (changed) {
                q.push_back(p - 2);
                q.push_back(p - 1);
                q.push_back(p);
                q.push_back(p + 1);
                q.push_back(p + 2);
            }
        }
        for (int64 p = nz.lo; p < nz.lo + (int64)nz.d.size(); ++p)
            if (nz.get(p) == 1) result.push_back(p);
        aidx = j + 1;
    }
    sort(result.begin(), result.end(), greater<int64>());
    return result;
}

#ifndef LOCAL_TEST
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<pair<int64, int64>> in;
    in.reserve(N);
    for (int i = 0; i < N; ++i) {
        int64 a, b;
        cin >> a >> b;
        in.emplace_back(b, a);
    }
    vector<int64> ans = decode(in);
    cout << ans.size() << "\n";
    for (size_t i = 0; i < ans.size(); ++i) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    if (!ans.empty()) cout << "\n";
    return 0;
}
#endif
