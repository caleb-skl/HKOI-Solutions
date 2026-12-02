// T25G4 Grand School Award (interactive)
// Medals: Bronze = 1, Silver = 2, Gold = 5 points; each type present.
// Query "? KA a... KB b..." compares the total points of two disjoint
// groups; reply '<' (A<B), '>' (A>B), '=' (equal). Answer "! s".
//
// Method (singleton comparisons only): hunt for a chain of three
// students with pairwise distinct medals. Maintain representatives
// lo < hi of two distinct values; every other student is compared
// against one representative (the one whose equal-class is larger so
// far, to keep the common case at one comparison):
//   '='  -> same medal as that representative (recorded);
//   a result strictly outside [lo, hi] or strictly between them
//        completes a chain of three distinct values, which must be
//        Bronze < Silver < Gold in that order -- every recorded
//        student is then classified, and each remaining student is
//        classified by one comparison against the known Silver.
#include <bits/stdc++.h>
using namespace std;

// Compare singleton {a} vs singleton {b}: +1 if val[a]>val[b],
// -1 if val[a]<val[b], 0 if equal. IDs are 0-based here.
static int cmp_single(int a, int b) {
    cout << "? 1 " << a + 1 << " 1 " << b + 1 << "\n" << flush;
    char c;
    cin >> c;
    if (c == '>') return 1;
    if (c == '<') return -1;
    return 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    const char MEDAL[4] = {'?', 'B', 'S', 'G'}; // rank 1..3
    for (int tc = 0; tc < T; ++tc) {
        int N;
        cin >> N;
        vector<int> ans(N, 0); // rank 1=B, 2=S, 3=G; 0 = unknown
        vector<int> rel(N, -1); // 0 = same as lo rep, 1 = same as hi rep
        int lo = 0, hi = -1;   // representative students, val[lo] < val[hi]
        rel[0] = 0;
        long cntLo = 1, cntHi = 0;
        int silver = -1;       // a student known to be Silver, once pinned
        int nexti = 1;         // next unprocessed student
        bool pinned = false;
        // Phase 1: find a second distinct value.
        for (; nexti < N && hi < 0; ++nexti) {
            int r = cmp_single(nexti, lo);
            if (r == 0) {
                rel[nexti] = 0; ++cntLo;
            } else if (r > 0) {
                hi = nexti; rel[nexti] = 1; cntHi = 1;
            } else {
                // New minimum: the old lo class becomes the hi class.
                for (int j = 0; j < nexti; ++j)
                    if (rel[j] == 0) rel[j] = 1;
                hi = lo; cntHi = cntLo;
                lo = nexti; rel[nexti] = 0; cntLo = 1;
            }
        }
        // Phase 2: process students against lo/hi until a chain pins.
        for (; nexti < N && !pinned; ++nexti) {
            int y = nexti;
            int first = (cntHi > cntLo) ? hi : lo;
            int second = (first == lo) ? hi : lo;
            int r1 = cmp_single(y, first);
            if (r1 == 0) {
                rel[y] = (first == lo) ? 0 : 1;
                if (first == lo) ++cntLo; else ++cntHi;
                continue;
            }
            // y is on a definite side of `first`.
            bool yAboveFirst = (r1 > 0);
            if (first == lo && !yAboveFirst) {
                // y < lo < hi : chain (y, lo, hi) = (B, S, G)
                ans[y] = 1; silver = lo;
                for (int j = 0; j < N; ++j)
                    if (rel[j] == 0) ans[j] = 2;
                    else if (rel[j] == 1) ans[j] = 3;
                pinned = true;
            } else if (first == hi && yAboveFirst) {
                // lo < hi < y : chain (lo, hi, y) = (B, S, G)
                ans[y] = 3; silver = hi;
                for (int j = 0; j < N; ++j)
                    if (rel[j] == 0) ans[j] = 1;
                    else if (rel[j] == 1) ans[j] = 2;
                pinned = true;
            } else {
                int r2 = cmp_single(y, second);
                if (r2 == 0) {
                    rel[y] = (second == lo) ? 0 : 1;
                    if (second == lo) ++cntLo; else ++cntHi;
                } else if (first == lo) {
                    // lo < y, and y vs hi is strict:
                    if (r2 < 0) { // lo < y < hi : (lo, y, hi) = (B, S, G)
                        ans[y] = 2; silver = y;
                        for (int j = 0; j < N; ++j)
                            if (rel[j] == 0) ans[j] = 1;
                            else if (rel[j] == 1) ans[j] = 3;
                    } else {      // lo < hi < y : (lo, hi, y) = (B, S, G)
                        ans[y] = 3; silver = hi;
                        for (int j = 0; j < N; ++j)
                            if (rel[j] == 0) ans[j] = 1;
                            else if (rel[j] == 1) ans[j] = 2;
                    }
                    pinned = true;
                } else {
                    // y < hi, and y vs lo is strict:
                    if (r2 > 0) { // lo < y < hi : (lo, y, hi) = (B, S, G)
                        ans[y] = 2; silver = y;
                        for (int j = 0; j < N; ++j)
                            if (rel[j] == 0) ans[j] = 1;
                            else if (rel[j] == 1) ans[j] = 3;
                    } else {      // y < lo < hi : (y, lo, hi) = (B, S, G)
                        ans[y] = 1; silver = lo;
                        for (int j = 0; j < N; ++j)
                            if (rel[j] == 0) ans[j] = 2;
                            else if (rel[j] == 1) ans[j] = 3;
                    }
                    pinned = true;
                }
            }
        }
        // Phase 3: classify the rest against the known Silver.
        for (int j = 0; j < N; ++j) {
            if (ans[j] != 0) continue;
            int r = cmp_single(j, silver);
            ans[j] = (r == 0 ? 2 : (r > 0 ? 3 : 1));
        }
        string out;
        out.reserve(N);
        for (int j = 0; j < N; ++j) out.push_back(MEDAL[ans[j]]);
        cout << "! " << out << "\n" << flush;
    }
    return 0;
}
