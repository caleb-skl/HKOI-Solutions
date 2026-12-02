// PL23B - Binary Bracket
// For a bracket segment S and player w in S, let cost_S(w) be the
// minimum number of upsets inside S when w wins S. Merging two halves
// L, R: w in L additionally pays cost_L(w) + min over opponents u in R
// of (cost_R(u) + [P_w < P_u - X]). The inner minimum splits by
// whether P_u <= P_w + X (no upset) or P_u > P_w + X (one upset), so
// each segment keeps its players sorted by power together with
// prefix and suffix minima of cost; the split point is found with a
// monotone two-pointer scan because queries within a half are made in
// ascending power order. K levels of merging give cost_root(w) for
// every player w. Flat double-buffered arrays: O(N) work and memory
// per level, N = 2^K <= 2^18.
#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int K;
    long long X;
    if (!(cin >> K >> X)) return 0;
    int N = 1 << K;
    vector<long long> P(N);
    for (int i = 0; i < N; i++) cin >> P[i];

    vector<int> ordA(N), ordB(N), cstA(N, 0), cstB(N, 0);
    vector<int> pref(N), suff(N), add(N);
    iota(ordA.begin(), ordA.end(), 0);
    int *ordCur = ordA.data(), *ordNxt = ordB.data();
    int *cstCur = cstA.data(), *cstNxt = cstB.data();

    for (int level = 0; level < K; level++) {
        int seg = 1 << level;        // players per segment at this level
        // Prefix/suffix minima of cstCur within each segment.
        for (int base = 0; base < N; base += seg) {
            int run = INF;
            for (int i = base; i < base + seg; i++) { run = min(run, cstCur[i]); pref[i] = run; }
            run = INF;
            for (int i = base + seg - 1; i >= base; i--) { run = min(run, cstCur[i]); suff[i] = run; }
        }
        // Merge each pair of sibling segments.
        for (int base = 0; base < N; base += 2 * seg) {
            int a0 = base, a1 = base + seg, b0 = a1, b1 = base + 2 * seg;
            // Added cost for A's players (query B's minima).
            int split = b0;
            for (int i = a0; i < a1; i++) {
                long long thr = P[ordCur[i]] + X;
                while (split < b1 && P[ordCur[split]] <= thr) ++split;
                int best = INF;
                if (split > b0) best = min(best, pref[split - 1]);
                if (split < b1) best = min(best, suff[split] + 1);
                add[i] = best;
            }
            // Added cost for B's players (query A's minima).
            split = a0;
            for (int i = b0; i < b1; i++) {
                long long thr = P[ordCur[i]] + X;
                while (split < a1 && P[ordCur[split]] <= thr) ++split;
                int best = INF;
                if (split > a0) best = min(best, pref[split - 1]);
                if (split < a1) best = min(best, suff[split] + 1);
                add[i] = best;
            }
            // Merge the two power-sorted ranges into the parent range.
            int i = a0, j = b0, t = base;
            while (i < a1 || j < b1) {
                if (j == b1 || (i < a1 && P[ordCur[i]] <= P[ordCur[j]])) {
                    ordNxt[t] = ordCur[i]; cstNxt[t] = cstCur[i] + add[i]; ++i; ++t;
                } else {
                    ordNxt[t] = ordCur[j]; cstNxt[t] = cstCur[j] + add[j]; ++j; ++t;
                }
            }
        }
        swap(ordCur, ordNxt);
        swap(cstCur, cstNxt);
    }
    vector<int> ans(N);
    for (int i = 0; i < N; i++) ans[ordCur[i]] = cstCur[i];
    for (int i = 0; i < N; i++) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << "\n";
    return 0;
}
