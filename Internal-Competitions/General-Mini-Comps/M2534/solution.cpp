#include <bits/stdc++.h>
using namespace std;

// M2534 Inversion Minimization (function task).
// minimum_inversions(N, K, A): replace each -1 by a value in [1, K]
// minimising the inversion count.
//
// Inversions split into: known-known pairs (fixed), unknown-known pairs
// and unknown-unknown pairs. For an unknown at position i filled with v,
// its cost against known entries is f_i(v) = #{known j < i : A_j > v} +
// #{known j > i : A_j < v}. Rounding any filled value DOWN to the
// largest known value <= it (or 1) never increases any f_i and never
// creates an inversion, so an optimum exists using only candidate
// values = distinct known values plus 1. A DP over the unknowns in
// position order, with prefix/suffix minima over the sorted candidate
// values (an unknown-unknown pair costs 1 exactly when the earlier
// value exceeds the later one), gives the exact minimum. The DP is
// O(#unknowns x #candidates), fine for the small and medium subtasks.

long long minimum_inversions(int N, long long K, vector<long long> A) {
    vector<long long> vals;
    for (long long x : A) if (x != -1) vals.push_back(x);
    if (vals.empty()) return 0;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    // fixed inversions among known entries (coordinate-compressed BIT)
    int D = (int)vals.size();
    vector<long long> bit(D + 1, 0);
    auto bitAdd = [&](int i, long long d) { for (i++; i <= D; i += i & (-i)) bit[i] += d; };
    auto bitSum = [&](int i) { long long s = 0; for (i++; i > 0; i -= i & (-i)) s += bit[i]; return s; };
    long long fixed = 0, seen = 0;
    for (long long x : A) {
        if (x == -1) continue;
        int id = lower_bound(vals.begin(), vals.end(), x) - vals.begin();
        fixed += seen - bitSum(id); // previous known greater than x
        bitAdd(id, 1);
        seen++;
    }
    // candidate values: distinct known values, plus 1
    vector<long long> cand = vals;
    if (cand.front() != 1) cand.insert(cand.begin(), 1);
    int C = (int)cand.size();
    // f_i for each unknown, for each candidate value:
    //   greaterBefore(v) via prefix counts of known values,
    //   smallerAfter(v) via suffix counts.
    // Sweep positions once, maintaining Fenwick trees over known values
    // before/after; per unknown evaluate all candidates in O(C).
    vector<long long> bitB(D + 1, 0), bitA(D + 1, 0);
    auto add = [&](vector<long long> &b, int i, long long d) { for (i++; i <= D; i += i & (-i)) b[i] += d; };
    auto sum = [&](vector<long long> &b, int i) { long long s = 0; for (i++; i > 0; i -= i & (-i)) s += b[i]; return s; };
    for (long long x : A) if (x != -1) add(bitA, lower_bound(vals.begin(), vals.end(), x) - vals.begin(), 1);
    long long knownBefore = 0, knownAfter = seen;
    const long long INF = (long long)4e18;
    vector<long long> dpPrev(C, INF), dpCur(C, INF);
    bool first = true;
    for (int i = 0; i < N; i++) {
        long long x = A[i];
        if (x != -1) {
            int id = lower_bound(vals.begin(), vals.end(), x) - vals.begin();
            add(bitA, id, -1); knownAfter--;
            add(bitB, id, 1); knownBefore++;
            continue;
        }
        // f_i(cand[c]) for all c
        for (int c = 0; c < C; c++) {
            long long v = cand[c];
            int idv = lower_bound(vals.begin(), vals.end(), v) - vals.begin();
            long long cntLeBefore, cntLtAfter;
            if (idv < D && vals[idv] == v) {
                cntLeBefore = sum(bitB, idv);
                cntLtAfter = (idv > 0) ? sum(bitA, idv - 1) : 0;
            } else {
                // v not a known value (only possible for v == 1 inserted)
                cntLeBefore = (idv > 0) ? sum(bitB, idv - 1) : 0;
                cntLtAfter = (idv > 0) ? sum(bitA, idv - 1) : 0;
            }
            long long greaterBefore = knownBefore - cntLeBefore;
            long long f = greaterBefore + cntLtAfter;
            if (first) {
                dpCur[c] = f;
            } else {
                long long best = INF;
                // previous value <= v: prefix min of dpPrev up to c
                // previous value > v: suffix min + 1
                // (computed below with running minima)
                dpCur[c] = f; // placeholder, fixed after loop
                (void)best;
            }
        }
        if (!first) {
            // prefix minima and suffix minima of dpPrev
            vector<long long> pref(C), suff(C);
            for (int c = 0; c < C; c++) pref[c] = dpPrev[c] + (c ? min(pref[c - 1] - 0, dpPrev[c]) * 0 : 0), pref[c] = min(c ? pref[c - 1] : (long long)INF, dpPrev[c]);
            for (int c = C - 1; c >= 0; c--) suff[c] = min(c + 1 < C ? suff[c + 1] : (long long)INF, dpPrev[c]);
            for (int c = 0; c < C; c++) {
                long long bestPrev = pref[c];
                if (c + 1 < C) bestPrev = min(bestPrev, suff[c + 1] + 1);
                // dpCur[c] currently holds f; recompute f? f stored above.
                dpCur[c] += bestPrev;
            }
        }
        dpPrev = dpCur;
        fill(dpCur.begin(), dpCur.end(), INF);
        first = false;
    }
    long long best = INF;
    for (long long v : dpPrev) best = min(best, v);
    if (first) best = 0; // no unknowns
    return fixed + best;
}

#ifdef LOCAL_TEST
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long K;
    if (!(cin >> N >> K)) return 0;
    vector<long long> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    cout << minimum_inversions(N, K, A) << "\n";
    return 0;
}
#endif
