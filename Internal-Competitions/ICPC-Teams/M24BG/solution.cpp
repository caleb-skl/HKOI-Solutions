// M24BG Graphics Painting!
// Produce the target grid with whole-row / whole-column paints.
// Solved by peeling from the end: the last operation of any valid
// sequence paints one full row or column, whose cells in the final
// grid are therefore all one colour. So repeatedly find a row or
// column whose not-yet-peeled cells are constant, record it as the
// next-from-last operation, and peel it; the recorded operations
// in reverse order paint the grid. If at some point no line is
// constant while cells remain, the grid is unachievable (e.g.
// [[1,2],[2,1]]); the statement does not discuss such grids, and
// none is expected -- in that case we output 0 operations.
// Per-line colour counts are kept in hash maps so each cell is
// processed O(1) times when its row and column are peeled.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    long long C;
    if (!(cin >> n >> m >> C)) return 0;
    vector<vector<int>> a(n, vector<int>(m));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) cin >> a[i][j];
    vector<unordered_map<int,int>> rowCnt(n), colCnt(m);
    vector<int> rowRem(n, m), colRem(m, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            rowCnt[i][a[i][j]]++;
            colCnt[j][a[i][j]]++;
        }
    vector<char> rowDone(n, 0), colDone(m, 0);
    vector<char> cellGone(n * m, 0);
    queue<pair<int,int>> q;  // (kind, idx): 0 = row, 1 = column
    vector<char> inQ(n + m, 0);
    auto maybePush = [&](int kind, int idx) {
        if (kind == 0) {
            if (rowDone[idx] || inQ[idx]) return;
            if (rowRem[idx] == 0 || rowCnt[idx].size() <= 1) { q.push({0, idx}); inQ[idx] = 1; }
        } else {
            if (colDone[idx] || inQ[n + idx]) return;
            if (colRem[idx] == 0 || colCnt[idx].size() <= 1) { q.push({1, idx}); inQ[n + idx] = 1; }
        }
    };
    for (int i = 0; i < n; i++) maybePush(0, i);
    for (int j = 0; j < m; j++) maybePush(1, j);
    struct Op { char kind; int idx; int col; };
    vector<Op> ops;  // in peeling order (last operation first)
    long long remaining = 1LL * n * m;
    while (!q.empty() && remaining > 0) {
        auto [kind, idx] = q.front(); q.pop();
        if (kind == 0) {
            if (rowDone[idx]) continue;
            rowDone[idx] = 1;
            if (rowRem[idx] == 0) continue;
            if (rowCnt[idx].size() > 1) continue;  // not actually constant
            int col = rowCnt[idx].begin()->first;
            ops.push_back({'R', idx + 1, col});
            for (int j = 0; j < m; j++) {
                if (cellGone[idx * m + j]) continue;
                cellGone[idx * m + j] = 1;
                remaining--;
                auto it = colCnt[j].find(a[idx][j]);
                if (--(it->second) == 0) colCnt[j].erase(it);
                colRem[j]--;
                maybePush(1, j);
            }
        } else {
            if (colDone[idx]) continue;
            colDone[idx] = 1;
            if (colRem[idx] == 0) continue;
            if (colCnt[idx].size() > 1) continue;
            int col = colCnt[idx].begin()->first;
            ops.push_back({'C', idx + 1, col});
            for (int i = 0; i < n; i++) {
                if (cellGone[i * m + idx]) continue;
                cellGone[i * m + idx] = 1;
                remaining--;
                auto it = rowCnt[i].find(a[i][idx]);
                if (--(it->second) == 0) rowCnt[i].erase(it);
                rowRem[i]--;
                maybePush(0, i);
            }
        }
    }
    if (remaining > 0) {
        // Unachievable grid (no constant line to peel); see README.
        cout << 0 << "\n";
        return 0;
    }
    cout << ops.size() << "\n";
    for (int i = (int)ops.size() - 1; i >= 0; i--)
        cout << ops[i].kind << ' ' << ops[i].idx << ' ' << ops[i].col << "\n";
    return 0;
}
