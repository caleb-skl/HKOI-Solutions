// M2303 Valentine Printer
// The head moves only down/left/right and must finish each
// row's '#' cells before descending.  Only the span
// [l_i, r_i] of '#' cells in a row matters.  DP over the
// rows that contain '#': dp[0/1] = minimum moves to finish
// the row ending at its left/right end.  Entering a row at
// column c, covering [l, r] and ending at l costs
// min(|c - r| + (r - l), |c - l| + 2(r - l)); ending at r
// is symmetric.  Descending from the previous '#' row costs
// the row distance.  The first '#' row can be entered at
// any column (the head starts anywhere on row 1), so it
// costs just its span plus the descent from row 1.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int R, C;
    if (!(cin >> R >> C)) return 0;
    struct RowSpan { int row, l, r; };
    vector<RowSpan> rows;
    for (int i = 0; i < R; i++) {
        string s;
        cin >> s;
        int l = -1, r = -1;
        for (int j = 0; j < C; j++) if (s[j] == '#') { if (l < 0) l = j; r = j; }
        if (l >= 0) rows.push_back({i, l, r});
    }
    if (rows.empty()) { cout << 0 << "\n"; return 0; }
    const long long INF = (long long)4e18;
    // first row: start anywhere on row 0 (index 0), descend to rows[0].row
    long long dpL = rows[0].row + (rows[0].r - rows[0].l);
    long long dpR = dpL;
    int prevL = rows[0].l, prevR = rows[0].r, prevRow = rows[0].row;
    for (size_t i = 1; i < rows.size(); i++) {
        int l = rows[i].l, r = rows[i].r;
        long long down = rows[i].row - prevRow;
        auto coverEndL = [&](long long dp, int c) {
            return dp + down + min( llabs((long long)c - r) + (r - l),
                                    llabs((long long)c - l) + 2LL * (r - l) );
        };
        auto coverEndR = [&](long long dp, int c) {
            return dp + down + min( llabs((long long)c - l) + (r - l),
                                    llabs((long long)c - r) + 2LL * (r - l) );
        };
        long long nL = min(coverEndL(dpL, prevL), coverEndL(dpR, prevR));
        long long nR = min(coverEndR(dpL, prevL), coverEndR(dpR, prevR));
        dpL = nL; dpR = nR;
        prevL = l; prevR = r; prevRow = rows[i].row;
    }
    cout << min(dpL, dpR) << "\n";
    return 0;
}
