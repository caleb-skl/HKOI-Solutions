// M2103 Social Distancing and Virtual New Year Visits
// Operations: cancel a visit (cost C each), or rearrange
// the remaining visits into ANY order (flat cost R per
// rearrangement; one suffices).  The final sequence must
// have every prefix sum >= 0 and total sum > 0; if no
// choice works, output -1.
// No rearrangement: keep a subsequence whose prefixes stay
// >= 0 with the fewest drops - the classic greedy scanning
// in order, keeping a running sum, and whenever it goes
// negative dropping the most negative visit kept so far.
// If the kept total is 0, one kept negative must also be
// dropped (raising the total above 0); an empty kept
// sequence is infeasible.
// With rearrangement: any kept set with total > 0 can be
// ordered feasibly (positives first), so minimise drops to
// make the total positive: drop the largest-|value|
// negatives first.
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
const int64 INF64 = (int64)4e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    int64 R, C;
    if (!(cin >> N >> R >> C)) return 0;
    vector<int64> A(N);
    for (auto& a : A) cin >> a;
    int64 total = 0;
    for (auto a : A) total += a;

    // Path 1: no rearrangement
    int64 drops1 = INF64;
    {
        int64 s = 0;
        priority_queue<int64> worst; // most negative kept on top (as positive |value|)
        int64 drops = 0;
        int64 keptNeg = 0;
        for (int64 a : A) {
            s += a;
            if (a < 0) { worst.push(-a); keptNeg++; }
            if (s < 0) {
                int64 d = worst.top(); worst.pop();
                s += d;
                drops++;
                keptNeg--;
            }
        }
        int64 kept = N - drops;
        if (kept > 0) {
            if (s == 0) {
                // need total > 0: drop one kept negative (must exist:
                // kept elements are nonzero and sum to 0)
                if (keptNeg > 0) drops1 = drops + 1;
            } else {
                drops1 = drops;
            }
        }
    }
    // Path 2: one rearrangement
    int64 drops2 = INF64;
    {
        if (total > 0) {
            drops2 = 0;
        } else {
            vector<int64> negs;
            for (int64 a : A) if (a < 0) negs.push_back(-a);
            sort(negs.begin(), negs.end(), greater<int64>());
            int64 t = total;
            int64 d = 0;
            for (int64 v : negs) {
                t += v;
                d++;
                if (t > 0) { drops2 = d; break; }
            }
        }
    }
    int64 ans = INF64;
    if (drops1 != INF64) ans = min(ans, drops1 * C);
    if (drops2 != INF64) ans = min(ans, R + drops2 * C);
    if (ans == INF64) cout << -1 << "\n";
    else cout << ans << "\n";
    return 0;
}
