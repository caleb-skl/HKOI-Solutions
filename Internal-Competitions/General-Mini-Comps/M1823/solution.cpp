// M1823 Wet Corridor
// Interpretation (see README): a move slides a foot rightwards in its
// row to the first dry tile, or to column N if there is none; a diagonal
// move switches row at the next column and then slides the same way.
// A shoe gets wet only on tiles it stops on, so a foot's wet count is
// fixed (its start tile, plus the final tile if the slide runs out of
// dry tiles there).  The feet therefore decouple: answer =
// minMoves(left) + minMoves(right) + max(wetLeft, wetRight), each
// minimum found by BFS over the dry-tile stops of the two rows.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<string> g(2);
    cin >> g[0] >> g[1];
    if (N == 1) {
        int wet = max(g[0][0] == 'W' ? 1 : 0, g[1][0] == 'W' ? 1 : 0);
        cout << wet << "\n";
        return 0;
    }
    // stops[r]: sorted columns where a slide in row r can end:
    // every dry column, plus N (a slide always stops by N at the latest).
    vector<vector<int>> stops(2);
    vector<vector<int>> posInStops(2, vector<int>(N + 2, -1));
    for (int r = 0; r < 2; r++) {
        for (int c = 1; c <= N; c++)
            if (g[r][c - 1] == 'D' || c == N) stops[r].push_back(c);
        for (int i = 0; i < (int)stops[r].size(); i++) posInStops[r][stops[r][i]] = i;
    }
    // nextStop[r][i]: index of the first stop in row r after stops[r][i]
    // (sliding right in the same row); -1 if none (already at N).
    // For a diagonal from (r, c): the foot enters row 1-r at column c+1
    // and slides to the first stop of row 1-r at column >= c+1.
    auto minMoves = [&](int home) {
        // state: (row, stop index in that row). Start: (home, column 1) --
        // column 1 may not be a stop in its row (if wet and N > 1); model
        // the start as a virtual stop inserted at the front.
        // BFS with dist arrays over (row, index into augmented stops).
        vector<vector<int>> aug(2);
        for (int r = 0; r < 2; r++) {
            aug[r] = stops[r];
            if (r == home && (aug[r].empty() || aug[r][0] != 1))
                aug[r].insert(aug[r].begin(), 1);
        }
        vector<vector<int>> idx(2, vector<int>(N + 2, -1));
        for (int r = 0; r < 2; r++)
            for (int i = 0; i < (int)aug[r].size(); i++) idx[r][aug[r][i]] = i;
        vector<vector<int>> dist(2);
        for (int r = 0; r < 2; r++) dist[r].assign(aug[r].size(), -1);
        queue<pair<int, int>> q;
        dist[home][idx[home][1]] = 0;
        q.emplace(home, idx[home][1]);
        while (!q.empty()) {
            auto [r, i] = q.front(); q.pop();
            int c = aug[r][i];
            int d = dist[r][i];
            if (r == home && c == N) return d;
            if (c == N) continue; // stuck at N in the wrong row
            // slide in same row: next stop after c
            if (i + 1 < (int)aug[r].size() && dist[r][i + 1] < 0) {
                dist[r][i + 1] = d + 1;
                q.emplace(r, i + 1);
            }
            // diagonal: enter other row at c+1, slide to first stop >= c+1
            int nr = 1 - r;
            int j = lower_bound(aug[nr].begin(), aug[nr].end(), c + 1) - aug[nr].begin();
            if (j < (int)aug[nr].size() && dist[nr][j] < 0) {
                dist[nr][j] = d + 1;
                q.emplace(nr, j);
            }
        }
        return INT_MAX; // unreachable in this model
    };
    int wetL = (g[0][0] == 'W') + (g[0][N - 1] == 'W');
    int wetR = (g[1][0] == 'W') + (g[1][N - 1] == 'W');
    // A foot's final tile wets it only if its last slide ends there
    // because no dry tile remained; if (home, N) is dry the count is
    // just the start tile.  wet above counts the final tile whenever it
    // is W -- exactly the run-out case.  (If (home, N) is W, every slide
    // into N stops there wet; the start tile is counted once.)
    int ans = minMoves(0) + minMoves(1) + max(wetL, wetR);
    cout << ans << "\n";
    return 0;
}
