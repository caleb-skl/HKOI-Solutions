// M0813 Breaking Metal Chains
// NOTE: the judge page rotates between two different statements
// under this title.  This solution implements the "Alice"
// variant (the one served last in the research session and the
// only self-consistent one): from one chain of L rings, produce
// chains of lengths a_1..a_N (sum a_i <= L), where opening a
// ring removes it from its chain and an opened ring can later
// be closed into a chain; one open+close pair is one operation.
// The other variant ("Doraemon") has samples that violate ring
// conservation (its sample 1 needs 2+4+7 = 13 rings from a
// 10-ring chain), so it cannot be the intended problem.
//
// Model: opening k rings leaves at most k + 1 unopened segments
// and a pool of k opened rings.  In an optimal solution every
// target chain uses at most one segment (chains of >= 2
// segments glued by rings are dominated: reducing the glue by
// one segment lowers both counts).  A chain is then either a
// single segment with r >= 0 opened rings attached (its segment
// has length a_i - r, so r <= a_i - 1), or built from rings
// alone (r = a_i).  Let the t smallest chains be rings-only and
// J = N - t the rest; the rings used in chains, R, ranges over
// [prefix[t], sum a - J].  Feasibility for a given R: k >= R,
// the unopened leftover Lambda = (L - sum a) + R - k >= 0, and
// the segment chains fit in the pieces: J <= k if Lambda > 0,
// J <= k + 1 if Lambda = 0.  Hence the best k for this t is
// J - 1 when R = J - 1 - (L - sum a) lies in range (Lambda = 0),
// and otherwise max(J, prefix[t]) when some R in range reaches
// J - (L - sum a).  Take the minimum over t.
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    i64 L;
    int N;
    if (!(cin >> L >> N)) return 0;
    vector<i64> a(N);
    i64 sum = 0;
    for (int i = 0; i < N; i++) { cin >> a[i]; sum += a[i]; }
    sort(a.begin(), a.end());
    i64 spare = L - sum;
    i64 best = LLONG_MAX;
    i64 pref = 0;
    for (int t = 0; t <= N; t++) {
        i64 J = N - t;                 // chains using a segment
        i64 Rmin = pref;               // rings used if segments are bare
        i64 Rmax = sum - J;            // rings used if segments are minimal
        if (J >= 1) {
            i64 Rstar = J - 1 - spare; // R making the leftover exactly 0 at k = J-1
            if (Rmin <= Rstar && Rstar <= Rmax) best = min(best, J - 1);
        }
        if (Rmax >= J - spare) best = min(best, max(J, Rmin));
        if (t < N) pref += a[t];
    }
    if (best == LLONG_MAX) best = -1; // only possible when sum a_i > L
    cout << best << "\n";
    return 0;
}
