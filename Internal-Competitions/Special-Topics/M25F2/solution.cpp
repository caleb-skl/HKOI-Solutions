// M25F2 Navigation 2 (function task).
// Anna writes on every cell (r, c) the value
//     1 + rowBand(r) + 16 * colBand(c)        (at most 239),
// where rowBand(r) = 2 * #{i : R_i < r} + (1 if some R_i = r),
// capturing exactly how r sits relative to the candidate
// rows, and colBand is the same for columns. Anna also stores
// N, K, R and C in globals, so Bruno - who sees only the 3x3
// window around his (unknown) cell - can decode the centre
// value into the set of rows and columns he might be on; the
// band determines the sign of (R_t - r) and (C_t - c) for
// every candidate t, hence a shortest first step for each t:
// 4 if already there, else a step reducing the Manhattan
// distance (row step preferred when both coordinates differ).
#include <bits/stdc++.h>
using namespace std;

void SetFlag(int r, int c, int value);

namespace {
int gN = 0, gK = 0;
vector<int> gR, gC;

int band(const vector<int>& coords, int x) {
    int less = 0, eq = 0;
    for (int v : coords) {
        if (v < x) less++;
        else if (v == x) eq = 1;
    }
    return 2 * less + eq;
}
}  // namespace

void Anna(int N, int K, vector<int> R, vector<int> C) {
    gN = N; gK = K; gR = R; gC = C;
    for (int r = 0; r < N; r++)
        for (int c = 0; c < N; c++)
            SetFlag(r, c, 1 + band(gR, r) + 16 * band(gC, c));
}

vector<int> Bruno(int K, vector<int> value) {
    int v = value[4] - 1;               // centre cell
    int rb = v % 16, cb = v / 16;
    // All rows/columns consistent with the decoded bands.
    vector<int> rows, cols;
    for (int x = 0; x < gN; x++) {
        if (band(gR, x) == rb) rows.push_back(x);
        if (band(gC, x) == cb) cols.push_back(x);
    }
    vector<int> ans;
    for (int t = 0; t < K; t++) {
        int dr = 0, dc = 0;
        for (int x : rows) dr = (gR[t] > x) - (gR[t] < x);
        for (int y : cols) dc = (gC[t] > y) - (gC[t] < y);
        int act;
        if (dr == 0 && dc == 0) act = 4;
        else if (dr > 0) act = 2;       // south
        else if (dr < 0) act = 3;       // north
        else if (dc > 0) act = 0;       // east
        else act = 1;                   // west
        ans.push_back(act);
    }
    return ans;
}
