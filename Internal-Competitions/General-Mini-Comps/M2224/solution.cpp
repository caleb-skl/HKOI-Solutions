// M2224 Cover the Graffiti
//
// A D x D wall has some cells painted (at least two). Cover every
// painted cell with EXACTLY N axis-aligned cell rectangles (N = 1
// or 2), minimising the SUM of the areas (overlap counted twice).
//
// Shrinking a rectangle to the bounding box of the painted cells
// assigned to it never hurts, so for N = 2 the problem is: split
// the painted cells into two groups minimising
// area(bbox G1) + area(bbox G2), where an empty group still costs
// 1 (a useless 1 x 1 sheet), giving the option totalArea + 1.
//
// Which splits can be optimal? Take an optimal split and shrink
// both boxes. The overall bounding box B has four sides; each side
// is attained by a painted cell of G1 or of G2, so one group, say
// G*, attains at least two sides of B. Moving every painted cell
// inside bbox(G*) into G* changes nothing for G* and can only
// shrink the other box, so G* = S ∩ bbox(G*) with bbox(G*) flush
// with B in at least two sides:
//   - two opposite sides flush  -> G* is a row band or column band
//     (all painted cells whose row / column lies in an interval);
//   - two adjacent sides flush  -> G* is a corner group: the
//     painted cells inside a rectangle anchored at a corner of B.
// So it suffices to try all bands and all corner groups. Bands are
// evaluated in O(P^2) with prefix/suffix row (column) aggregates,
// P = number of distinct painted columns (rows). Corner groups are
// evaluated for all four corners with a 2D prefix bounding-box DP
// in O(Pr * Pc); the complementary group's box is the merge of a
// row strip and a column strip, precomputed as suffix aggregates.
// Overall O(D^2 + K) time, K = number of painted cells.
#include <bits/stdc++.h>
using namespace std;

struct BBox {
    bool empty = true;
    int mnr = 0, mxr = 0, mnc = 0, mxc = 0;
    BBox() = default;
    BBox(int r, int c) : empty(false), mnr(r), mxr(r), mnc(c), mxc(c) {}
    void add(int r, int c) {
        if (empty) { *this = BBox(r, c); return; }
        mnr = min(mnr, r); mxr = max(mxr, r);
        mnc = min(mnc, c); mxc = max(mxc, c);
    }
    void merge(const BBox& o) {
        if (o.empty) return;
        add(o.mnr, o.mnc);
        add(o.mxr, o.mxc);
    }
    long long area() const {
        if (empty) return 0;
        return (long long)(mxr - mnr + 1) * (mxc - mnc + 1);
    }
};

// Cost of the second sheet when the first group is fixed: the
// complement's bounding-box area, or 1 if the complement is empty.
static long long secondCost(const BBox& complement) {
    return complement.empty ? 1 : complement.area();
}

long long solve(int D, int N, const vector<string>& g) {
    vector<pair<int,int>> pts;
    BBox all;
    for (int r = 0; r < D; r++)
        for (int c = 0; c < D; c++)
            if (g[r][c] == 'X') {
                pts.emplace_back(r, c);
                all.add(r, c);
            }
    long long totalArea = all.area();
    if (N == 1) return totalArea;

    long long ans = totalArea + 1;  // one real sheet + a useless 1x1

    // Coordinate compression over painted rows / columns.
    vector<int> R, C;
    R.reserve(pts.size()); C.reserve(pts.size());
    for (auto& p : pts) { R.push_back(p.first); C.push_back(p.second); }
    sort(R.begin(), R.end()); R.erase(unique(R.begin(), R.end()), R.end());
    sort(C.begin(), C.end()); C.erase(unique(C.begin(), C.end()), C.end());
    int Pr = (int)R.size(), Pc = (int)C.size();

    vector<BBox> rowBox(Pr), colBox(Pc);
    vector<char> present((size_t)Pr * Pc, 0);
    for (auto& p : pts) {
        int ri = lower_bound(R.begin(), R.end(), p.first) - R.begin();
        int ci = lower_bound(C.begin(), C.end(), p.second) - C.begin();
        rowBox[ri].add(p.first, p.second);
        colBox[ci].add(p.first, p.second);
        present[(size_t)ri * Pc + ci] = 1;
    }

    // ---- Bands over columns: group = cells with column in [l, r]. ----
    {
        vector<int> colMn(Pc), colMx(Pc);
        for (int j = 0; j < Pc; j++) { colMn[j] = colBox[j].mnr; colMx[j] = colBox[j].mxr; }
        vector<int> prefMn(Pc), prefMx(Pc), suffMn(Pc), suffMx(Pc);
        for (int j = 0; j < Pc; j++) {
            prefMn[j] = colMn[j]; prefMx[j] = colMx[j];
            if (j) { prefMn[j] = min(prefMn[j], prefMn[j-1]); prefMx[j] = max(prefMx[j], prefMx[j-1]); }
        }
        for (int j = Pc - 1; j >= 0; j--) {
            suffMn[j] = colMn[j]; suffMx[j] = colMx[j];
            if (j + 1 < Pc) { suffMn[j] = min(suffMn[j], suffMn[j+1]); suffMx[j] = max(suffMx[j], suffMx[j+1]); }
        }
        const int INF = 1e9;
        for (int l = 0; l < Pc; l++) {
            int runMn = INF, runMx = -INF;
            for (int r = l; r < Pc; r++) {
                runMn = min(runMn, colMn[r]);
                runMx = max(runMx, colMx[r]);
                long long area1 = (long long)(runMx - runMn + 1) * (C[r] - C[l] + 1);
                bool hasL = l > 0, hasR = r + 1 < Pc;
                long long area2;
                if (!hasL && !hasR) {
                    area2 = 1;
                } else {
                    int cmn = INF, cmx = -INF;
                    if (hasL) { cmn = min(cmn, prefMn[l-1]); cmx = max(cmx, prefMx[l-1]); }
                    if (hasR) { cmn = min(cmn, suffMn[r+1]); cmx = max(cmx, suffMx[r+1]); }
                    int cLo = hasL ? C[0] : C[r+1];
                    int cHi = hasR ? C[Pc-1] : C[l-1];
                    area2 = (long long)(cmx - cmn + 1) * (cHi - cLo + 1);
                }
                ans = min(ans, area1 + area2);
            }
        }
    }

    // ---- Bands over rows: group = cells with row in [t, b]. ----
    {
        vector<int> rowMn(Pr), rowMx(Pr);
        for (int i = 0; i < Pr; i++) { rowMn[i] = rowBox[i].mnc; rowMx[i] = rowBox[i].mxc; }
        vector<int> prefMn(Pr), prefMx(Pr), suffMn(Pr), suffMx(Pr);
        for (int i = 0; i < Pr; i++) {
            prefMn[i] = rowMn[i]; prefMx[i] = rowMx[i];
            if (i) { prefMn[i] = min(prefMn[i], prefMn[i-1]); prefMx[i] = max(prefMx[i], prefMx[i-1]); }
        }
        for (int i = Pr - 1; i >= 0; i--) {
            suffMn[i] = rowMn[i]; suffMx[i] = rowMx[i];
            if (i + 1 < Pr) { suffMn[i] = min(suffMn[i], suffMn[i+1]); suffMx[i] = max(suffMx[i], suffMx[i+1]); }
        }
        const int INF = 1e9;
        for (int t = 0; t < Pr; t++) {
            int runMn = INF, runMx = -INF;
            for (int b = t; b < Pr; b++) {
                runMn = min(runMn, rowMn[b]);
                runMx = max(runMx, rowMx[b]);
                long long area1 = (long long)(R[b] - R[t] + 1) * (runMx - runMn + 1);
                bool hasT = t > 0, hasB = b + 1 < Pr;
                long long area2;
                if (!hasT && !hasB) {
                    area2 = 1;
                } else {
                    int cmn = INF, cmx = -INF;
                    if (hasT) { cmn = min(cmn, prefMn[t-1]); cmx = max(cmx, prefMx[t-1]); }
                    if (hasB) { cmn = min(cmn, suffMn[b+1]); cmx = max(cmx, suffMx[b+1]); }
                    int rLo = hasT ? R[0] : R[b+1];
                    int rHi = hasB ? R[Pr-1] : R[t-1];
                    area2 = (long long)(rHi - rLo + 1) * (cmx - cmn + 1);
                }
                ans = min(ans, area1 + area2);
            }
        }
    }

    // ---- Corner groups, all four corners. ----
    // In transformed index space every corner is "top-left": the
    // group is {transformed row <= i, transformed col <= j}. A 2D
    // prefix DP gives its bounding box; the complement is the union
    // of a row strip and a column strip, from suffix aggregates.
    for (int flipR = 0; flipR < 2; flipR++) {
        for (int flipC = 0; flipC < 2; flipC++) {
            vector<int> rowOrd(Pr), colOrd(Pc);
            for (int i = 0; i < Pr; i++) rowOrd[i] = flipR ? Pr - 1 - i : i;
            for (int j = 0; j < Pc; j++) colOrd[j] = flipC ? Pc - 1 - j : j;
            // rowSuf[i] = bbox of painted cells in transformed rows >= i
            vector<BBox> rowSuf(Pr + 1), colSuf(Pc + 1);
            for (int i = Pr - 1; i >= 0; i--) {
                rowSuf[i] = rowSuf[i + 1];
                rowSuf[i].merge(rowBox[rowOrd[i]]);
            }
            for (int j = Pc - 1; j >= 0; j--) {
                colSuf[j] = colSuf[j + 1];
                colSuf[j].merge(colBox[colOrd[j]]);
            }
            vector<BBox> prev(Pc), cur(Pc);
            for (int i = 0; i < Pr; i++) {
                int ri = rowOrd[i];
                for (int j = 0; j < Pc; j++) {
                    int ci = colOrd[j];
                    BBox b = prev[j];
                    if (j) b.merge(cur[j - 1]);
                    if (present[(size_t)ri * Pc + ci]) b.add(R[ri], C[ci]);
                    cur[j] = b;
                    if (b.empty) continue;
                    BBox complement = rowSuf[i + 1];
                    complement.merge(colSuf[j + 1]);
                    ans = min(ans, b.area() + secondCost(complement));
                }
                swap(prev, cur);
            }
        }
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int D, N;
    if (!(cin >> D >> N)) return 0;
    vector<string> g(D);
    for (int i = 0; i < D; i++) cin >> g[i];
    cout << solve(D, N, g) << "\n";
    return 0;
}
