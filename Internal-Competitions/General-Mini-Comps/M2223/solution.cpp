// M2223 Drone Racing
//
// A 2 x N track. The drone starts at (bottom, 1), must visit every
// checkpoint 'p' and finish at (bottom, N). Moves: right along the
// bottom row (cost E_a), right along the top row (cost E_b), ascend
// within a column (cost U), descend within a column (cost 0). There
// is NO leftward move, and 'x' cells cannot be entered.
//
// Since the column index never decreases, each column is visited in
// one contiguous interval, so the checkpoint condition decomposes per
// column. DP over columns: dp[r] = minimum cost to stand on row r of
// the current column, having visited every checkpoint in all columns
// up to and including this one and finished this column's vertical
// moves.
//
// Within one column, entering on row e and leaving on row x, the rows
// occupied must include e, x and every checkpoint row of the column,
// and may only include non-obstacle rows. With two rows the cheapest
// vertical cost is:
//   * 0 if only row e == x is occupied (no other row required);
//   * 0 for top -> bottom (a single free descent) when both rows are
//     occupied;
//   * U otherwise (exactly one paid ascent is involved: bottom -> top,
//     or a there-and-back trip when e == x but both rows are needed).
// The transition to the next column adds the horizontal cost of the
// row the drone leaves on (E_b on top, E_a on bottom) and requires
// the target cell not to be an obstacle. Column 1 is initialised from
// the fixed start (bottom row, cost 0 before its vertical moves), and
// the answer is dp[bottom] at column N, or -1 if it stays infinite.
// O(N) time, O(1) extra memory, int64 throughout.
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll INF = (ll)4e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;
    string rowStr[2];  // rowStr[0] = top row, rowStr[1] = bottom row
    cin >> rowStr[0] >> rowStr[1];
    ll Ea, Eb, U;
    cin >> Ea >> Eb >> U;

    auto blocked = [&](int r, int c) { return rowStr[r][c] == 'x'; };

    // Cheapest vertical cost inside column c when entering on row e
    // and leaving on row x, visiting all checkpoint rows of column c.
    // Assumes the drone can stand on (e, c); (x, c) must be standable.
    auto vcost = [&](int c, int e, int x) -> ll {
        if (blocked(x, c)) return INF;
        bool needTop = rowStr[0][c] == 'p';
        bool needBottom = rowStr[1][c] == 'p';
        // Only row e occupied: possible iff e == x and no checkpoint
        // sits on the other row.
        if (e == x && ((e == 0 && !needBottom) || (e == 1 && !needTop)))
            return 0;
        // Both rows occupied: both cells must be enterable.
        if (blocked(0, c) || blocked(1, c)) return INF;
        if (e == 0 && x == 1) return 0;  // single free descent
        return U;                        // exactly one ascent involved
    };

    // Column 0: start fixed at (bottom, 0) with cost 0 before moving.
    ll dp[2] = {INF, INF};
    for (int x = 0; x < 2; x++) dp[x] = vcost(0, 1, x);

    for (int c = 1; c < N; c++) {
        ll ndp[2] = {INF, INF};
        for (int e = 0; e < 2; e++) {
            if (dp[e] == INF) continue;
            if (blocked(e, c)) continue;  // cannot fly into an obstacle
            ll base = dp[e] + (e == 0 ? Eb : Ea);
            for (int x = 0; x < 2; x++) {
                ll v = vcost(c, e, x);
                if (v == INF) continue;
                ndp[x] = min(ndp[x], base + v);
            }
        }
        dp[0] = ndp[0];
        dp[1] = ndp[1];
    }

    if (dp[1] >= INF / 2) cout << -1 << '\n';
    else cout << dp[1] << '\n';
    return 0;
}
