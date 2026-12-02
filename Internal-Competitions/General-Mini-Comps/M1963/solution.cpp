// M1963 Airship
// Meetings of pairs of lines a_i + s_i t.  count(T) = number of meetings
// with time <= T equals total pairs minus strictly concordant pairs
// (pairs ordered the same by position at time 0 and at time T), counted
// by sweeping ships in initial-position order with a Fenwick tree over
// positions at time T.
//
// The search over T is done on dyadic rationals T = m / 2^60 with EXACT
// integer keys key_i = a_i * 2^60 + s_i * m (in __int128), so counts and
// orderings have no floating-point error.  The meetings in (lo, hi] are
// exactly the pairs whose order flips between the order at lo (ties
// broken as just before lo) and the order at hi (ties broken as just
// after hi); the k-th meeting is then recovered from exact fractions.
#include <bits/stdc++.h>
using namespace std;
typedef __int128 i128;

int n;
long long Kglob;
vector<long long> A, S;
vector<int> order0;              // ships sorted by a (ties by index)
vector<long long> bitv;
void bitAdd(int idx, long long d) { for (int i = idx + 1; i <= n; i += i & -i) bitv[i] += d; }
long long bitSum(int idx) { long long s = 0; for (int i = idx + 1; i > 0; i -= i & -i) s += bitv[i]; return s; }

static vector<i128> keysAt(i128 m) {
    vector<i128> key(n);
    i128 base = (i128)1 << 60;
    for (int i = 0; i < n; i++) key[i] = (i128)A[i] * base + (i128)S[i] * m;
    return key;
}

// order of ships by position at time m / 2^60; ties broken by speed:
// after=true -> ascending s (just after the tie), false -> descending s.
static vector<int> orderAt(i128 m, bool after) {
    vector<i128> key = keysAt(m);
    vector<int> idx(n);
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(), [&](int i, int j) {
        if (key[i] != key[j]) return key[i] < key[j];
        return after ? (S[i] < S[j]) : (S[i] > S[j]);
    });
    return idx;
}

// meetings with time <= m / 2^60; unless `exact`, early-exits with some
// value < Kglob once the count is provably below Kglob.
static long long countMeet(i128 m, bool exact = false) {
    vector<i128> key = keysAt(m);
    vector<i128> sorted = key;
    sort(sorted.begin(), sorted.end());
    vector<int> comp(n);
    for (int i = 0; i < n; i++) comp[i] = lower_bound(sorted.begin(), sorted.end(), key[i]) - sorted.begin();
    fill(bitv.begin(), bitv.end(), 0);
    long long concordant = 0;
    long long limit = (long long)n * (n - 1) / 2 - Kglob; // concordant > limit => count < K
    int i = 0;
    while (i < n) {
        int j = i;
        while (j < n && A[order0[j]] == A[order0[i]]) j++;
        for (int t = i; t < j; t++) {
            int ship = order0[t];
            concordant += bitSum(comp[ship] - 1); // previous ships with strictly smaller position
            if (!exact && concordant > limit) return -1;
        }
        for (int t = i; t < j; t++) bitAdd(comp[order0[t]], 1);
        i = j;
    }
    return (long long)n * (n - 1) / 2 - concordant;
}

// exact fraction (num/den, den > 0) for the meeting of ships i, j
static void meetingFraction(int i, int j, long long& tn, long long& td, long long& pn, long long& pd) {
    tn = A[i] - A[j];
    td = S[j] - S[i];
    if (td < 0) { td = -td; tn = -tn; }
    // p = A[i] + S[i] * tn / td = (A[i]*td + S[i]*tn) / td
    __int128 pnum = (__int128)A[i] * td + (__int128)S[i] * tn;
    pn = (long long)pnum; // |pnum| <= 4e18 fits
    pd = td;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long k;
    if (!(cin >> n >> k)) return 0;
    Kglob = k;
    A.resize(n); S.resize(n);
    for (int i = 0; i < n; i++) cin >> A[i];
    for (int i = 0; i < n; i++) cin >> S[i];
    order0.resize(n);
    iota(order0.begin(), order0.end(), 0);
    sort(order0.begin(), order0.end(), [&](int i, int j) {
        if (A[i] != A[j]) return A[i] < A[j];
        return i < j;
    });
    bitv.assign(n + 2, 0);

    cout.setf(ios::fixed); cout << setprecision(12);
    if (countMeet(0, true) >= k) {
        // T* = 0: pairs with equal a, ordered by position (= a)
        long long need = k;
        int i = 0;
        while (i < n) {
            int j = i;
            while (j < n && A[order0[j]] == A[order0[i]]) j++;
            long long m = j - i, pairs = m * (m - 1) / 2;
            if (need > pairs) need -= pairs;
            else { cout << "0 " << (long double)A[order0[i]] << "\n"; return 0; }
            i = j;
        }
        return 0; // unreachable per the guarantee
    }
    i128 mLo = 0, mHi = (i128)1 << 60;
    while (countMeet(mHi) < k) { mLo = mHi; mHi *= 2; }
    const i128 WIDTH = (i128)1 << 40; // final time window 2^-20 s
    while (mHi - mLo > WIDTH) {
        i128 mid = (mLo + mHi) / 2;
        if (countMeet(mid) >= k) mHi = mid; else mLo = mid;
    }
    long long cntLo = countMeet(mLo, true);
    vector<int> ordB = orderAt(mLo, false), ordA = orderAt(mHi, true);
    vector<int> posA(n);
    for (int i = 0; i < n; i++) posA[ordA[i]] = i;
    struct Flip { long long tn, td, pn, pd; long long mult; };
    vector<Flip> flips;
    vector<int> cnt(n, 0);
    int l = 0;
    while (l < n) {
        int nonzero = 0, r = l;
        while (true) {
            int sb = ordB[r]; if (++cnt[sb] == 1) nonzero++; else if (cnt[sb] == 0) nonzero--;
            int sa = ordA[r]; if (--cnt[sa] == -1) nonzero++; else if (cnt[sa] == 0) nonzero--;
            r++;
            if (nonzero == 0) break;
        }
        int m = r - l;
        bool pureReverse = m > 1;
        for (int x = 0; x < m && pureReverse; x++)
            if (ordA[l + x] != ordB[r - 1 - x]) pureReverse = false;
        if (pureReverse && m > 700) {
            long long tn, td, pn, pd;
            meetingFraction(ordB[l], ordB[l + 1], tn, td, pn, pd);
            bool all = true;
            for (int x = l; x < r && all; x++) {
                int s = ordB[x];
                // A[s] + S[s] * tn/td == pn/pd ?
                __int128 lhs = ((__int128)A[s] * td + (__int128)S[s] * tn) * pd;
                __int128 rhs = (__int128)pn * td;
                if (lhs != rhs) all = false;
            }
            if (all && (__int128)tn * ((i128)1 << 60) > mLo * (i128)td) {
                flips.push_back({tn, td, pn, pd, (long long)m * (m - 1) / 2});
                l = r;
                continue;
            }
        }
        for (int x = l; x < r; x++) for (int y = x + 1; y < r; y++) {
            int i = ordB[x], j = ordB[y];
            if (posA[i] > posA[j]) {
                long long tn, td, pn, pd;
                meetingFraction(i, j, tn, td, pn, pd);
                // keep only meetings strictly after lo (t == lo is in cntLo)
                // tn/td > mLo / 2^60  <=>  tn * 2^60 > mLo * td
                if ((__int128)tn * ((i128)1 << 60) > mLo * (i128)td)
                    flips.push_back({tn, td, pn, pd, 1});
            }
        }
        l = r;
    }
    sort(flips.begin(), flips.end(), [](const Flip& x, const Flip& y) {
        __int128 lt = (__int128)x.tn * y.td, rt = (__int128)y.tn * x.td;
        if (lt != rt) return lt < rt;
        __int128 lp = (__int128)x.pn * y.pd, rp = (__int128)y.pn * x.pd;
        return lp < rp;
    });
    long long idx = k - cntLo - 1;
    for (auto& f : flips) {
        if (idx < f.mult) {
            long double t = (long double)f.tn / (long double)f.td;
            long double p = (long double)f.pn / (long double)f.pd;
            cout << t << ' ' << p << "\n";
            return 0;
        }
        idx -= f.mult;
    }
    return 0; // unreachable per the guarantee
}
