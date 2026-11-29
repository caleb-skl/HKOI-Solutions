// M2344 Nonogram
//
// Fill an R x C grid with black (1) / white (0) cells so that in every
// row and column the black runs have exactly the given lengths, in
// order. At least one solution is guaranteed.
//
// Line solving is done with a counting forward/backward DP over the
// line's run automaton (state: position, number of runs completed,
// currently in a gap). It yields the exact number of completions of
// the line consistent with the known cells, and for each cell in how
// many of them it is black: a cell is forced black iff that count is
// the total, forced white iff it is zero, and a total of zero is a
// contradiction. This is the same arc consistency as intersecting
// all consistent placements, but costs O(n * runs) instead of
// enumerating them. Propagation runs to a fixpoint with a worklist:
// a line is only reprocessed when a perpendicular line has fixed one
// of its cells, and the counts of the last processing are cached per
// line (at a fixpoint they describe the current grid exactly).
//
// If propagation stalls with unknown cells left, branch on the line
// whose cached completion count is smallest, trying its consistent
// placements in maximum-likelihood order against the perpendicular
// lines' marginal black probabilities. A child search only needs to
// re-propagate the branched line and its perpendiculars, since the
// parent state was already a fixpoint. The puzzle is guaranteed
// solvable, so the search always succeeds.
#include <bits/stdc++.h>
using namespace std;

int R, C;
vector<vector<int>> rowClues, colClues;
// Cached results of each line's last counting DP: lines 0..R-1 are
// rows, R..R+C-1 are columns.
long long lineTotal[60];
long long lineBlack[60][30];

// Counting DP line solver. getCell(t) / setCell(t, v) access the
// line's cells (v: -1 unknown, 0 white, 1 black). Returns false on
// contradiction; the positions it fixed are stored in
// fixed[0..fixedCnt), the completion count in totalOut, and the
// per-cell black counts in blackOut[0..n).
template <typename Get, typename Set>
bool solveLine(const vector<int>& runs, int n, Get getCell, Set setCell,
               int* fixed, int& fixedCnt, long long& totalOut,
               long long* blackOut) {
    int k = (int)runs.size();
    int st[30];
    for (int t = 0; t < n; t++) st[t] = getCell(t);
    // badBlack prefix sums: badBlack[t] = number of white cells in [0,t).
    int badBlack[31] = {0};
    for (int t = 0; t < n; t++) badBlack[t + 1] = badBlack[t] + (st[t] == 0);
    auto runFits = [&](int a, int len) {
        return badBlack[a + len] - badBlack[a] == 0;
    };
    // FC/BC[pos][i]: number of ways to fill the prefix [0,pos) /
    // suffix [pos,n) with runs [0,i) / [i,k) completed, currently in
    // a gap at pos.
    static thread_local long long FC[31][31], BC[31][31];
    for (int p = 0; p <= n; p++)
        for (int i = 0; i <= k; i++) FC[p][i] = BC[p][i] = 0;
    FC[0][0] = 1;
    for (int pos = 0; pos <= n; pos++)
        for (int i = 0; i <= k; i++) if (FC[pos][i] > 0) {
            if (pos < n && st[pos] != 1) FC[pos + 1][i] += FC[pos][i];
            if (i < k && pos + runs[i] <= n && runFits(pos, runs[i])) {
                int e = pos + runs[i];
                if (e == n) FC[n][i + 1] += FC[pos][i];
                else if (st[e] != 1) FC[e + 1][i + 1] += FC[pos][i];
            }
        }
    BC[n][k] = 1;
    for (int pos = n - 1; pos >= 0; pos--)
        for (int i = 0; i <= k; i++) {
            long long s = 0;
            if (st[pos] != 1) s += BC[pos + 1][i];
            if (i < k && pos + runs[i] <= n && runFits(pos, runs[i])) {
                int e = pos + runs[i];
                if (e == n) s += BC[n][i + 1];
                else if (st[e] != 1) s += BC[e + 1][i + 1];
            }
            BC[pos][i] = s;
        }
    totalOut = FC[n][k];
    if (totalOut == 0) return false;
    for (int t = 0; t < n; t++) blackOut[t] = 0;
    for (int i = 0; i < k; i++)
        for (int a = 0; a + runs[i] <= n; a++) {
            if (FC[a][i] == 0 || !runFits(a, runs[i])) continue;
            int e = a + runs[i];
            long long w = (e == n) ? BC[n][i + 1]
                : (st[e] != 1 ? BC[e + 1][i + 1] : 0);
            if (w == 0) continue;
            for (int t = a; t < e; t++) blackOut[t] += FC[a][i] * w;
        }
    fixedCnt = 0;
    for (int t = 0; t < n; t++) {
        if (st[t] != -1) continue;
        if (blackOut[t] == totalOut) { setCell(t, 1); fixed[fixedCnt++] = t; }
        else if (blackOut[t] == 0) { setCell(t, 0); fixed[fixedCnt++] = t; }
    }
    return true;
}

// Propagate to a fixpoint with a worklist, updating the per-line
// caches. seedLine < 0 seeds every line (used at the root); otherwise
// the grid differs from a previous fixpoint only in seedLine's cells,
// so seeding it and its perpendicular lines is enough. Returns false
// on contradiction.
bool propagate(vector<vector<int8_t>>& g, int seedLine) {
    int queue[1024];  // <= (R + C) initial + one enqueue per fixed cell
    bool inq[60] = {};
    int qh = 0, qt = 0;
    auto push = [&](int line) {
        if (!inq[line]) { inq[line] = true; queue[qt++] = line; }
    };
    if (seedLine < 0) {
        for (int i = 0; i < R + C; i++) push(i);
    } else {
        push(seedLine);
        if (seedLine < R) { for (int j = 0; j < C; j++) push(R + j); }
        else { for (int i = 0; i < R; i++) push(i); }
    }
    int fixed[30], fixedCnt;
    long long total, black[30];
    while (qh < qt) {
        int line = queue[qh++];
        inq[line] = false;
        if (line < R) {
            int i = line;
            auto get = [&](int t) { return (int)g[i][t]; };
            auto set = [&](int t, int v) { g[i][t] = (int8_t)v; };
            if (!solveLine(rowClues[i], C, get, set, fixed, fixedCnt,
                           total, black))
                return false;
            lineTotal[line] = total;
            for (int t = 0; t < C; t++) lineBlack[line][t] = black[t];
            for (int f = 0; f < fixedCnt; f++) push(R + fixed[f]);
        } else {
            int j = line - R;
            auto get = [&](int t) { return (int)g[t][j]; };
            auto set = [&](int t, int v) { g[t][j] = (int8_t)v; };
            if (!solveLine(colClues[j], R, get, set, fixed, fixedCnt,
                           total, black))
                return false;
            lineTotal[line] = total;
            for (int t = 0; t < R; t++) lineBlack[line][t] = black[t];
            for (int f = 0; f < fixedCnt; f++) push(fixed[f]);
        }
    }
    return true;
}

// Generate the placements of one line that are consistent with the
// known cells, pruning against them as runs are placed.
void genConsistent(const vector<int>& runs, int n, int idx, int pos,
                   uint32_t cur, uint32_t knownB, uint32_t knownW,
                   vector<uint32_t>& out) {
    if (idx == (int)runs.size()) {
        if ((cur & knownW) == 0 && (cur & knownB) == knownB)
            out.push_back(cur);
        return;
    }
    int need = 0;
    for (int i = idx; i < (int)runs.size(); i++) need += runs[i] + (i > idx);
    for (int start = pos; start + need <= n; start++) {
        // Cells [pos, start) would be white: a known black cell there
        // rules out this and every later start.
        uint32_t gap = (start == pos) ? 0
            : (((1u << start) - 1) ^ ((1u << pos) - 1));
        if (gap & knownB) break;
        uint32_t runMask = ((1u << runs[idx]) - 1) << start;
        if (runMask & knownW) continue;
        int e = start + runs[idx];
        if (e < n && (knownB & (1u << e))) continue;  // separator cell
        genConsistent(runs, n, idx + 1, e + 1, cur | runMask, knownB,
                      knownW, out);
    }
}

bool search(vector<vector<int8_t>>& g, int seedLine) {
    if (!propagate(g, seedLine)) return false;
    // Branch on the line (row or column) with the fewest consistent
    // completions, from the caches: it is the most constrained
    // unknown left, so its placements are few and each one fixes a
    // whole line. After propagation, a line with an unknown cell has
    // >= 2 completions, and a fully known line has exactly 1.
    long long bestTotal = LLONG_MAX;
    int bestLine = -1;  // 0..R-1 rows, R..R+C-1 columns
    for (int i = 0; i < R; i++) {
        bool hasUnknown = false;
        for (int j = 0; j < C; j++) if (g[i][j] == -1) hasUnknown = true;
        if (hasUnknown && lineTotal[i] < bestTotal) {
            bestTotal = lineTotal[i]; bestLine = i;
        }
    }
    for (int j = 0; j < C; j++) {
        bool hasUnknown = false;
        for (int i = 0; i < R; i++) if (g[i][j] == -1) hasUnknown = true;
        if (hasUnknown && lineTotal[R + j] < bestTotal) {
            bestTotal = lineTotal[R + j]; bestLine = R + j;
        }
    }
    if (bestLine == -1) return true;  // fully determined
    bool isRow = bestLine < R;
    int idx = isRow ? bestLine : bestLine - R;
    int n = isRow ? C : R;
    const vector<int>& clues = isRow ? rowClues[idx] : colClues[idx];
    uint32_t knownB = 0, knownW = 0;
    for (int t = 0; t < n; t++) {
        int v = isRow ? g[idx][t] : g[t][idx];
        if (v == 1) knownB |= 1u << t;
        else if (v == 0) knownW |= 1u << t;
    }
    vector<uint32_t> cons;
    genConsistent(clues, n, 0, 0, 0, knownB, knownW, cons);
    // Order placements by agreement with the perpendicular lines'
    // marginal black probabilities (maximum likelihood first), via
    // per-cell log-odds weights from the caches.
    double wgt[30];
    for (int t = 0; t < n; t++) {
        int perp = isRow ? R + t : t;
        double p = lineTotal[perp] > 0
            ? (double)lineBlack[perp][idx] / (double)lineTotal[perp] : 0.5;
        p = min(max(p, 1e-9), 1.0 - 1e-9);
        wgt[t] = log(p) - log(1.0 - p);
    }
    vector<pair<double, uint32_t>> scored;
    scored.reserve(cons.size());
    for (uint32_t p : cons) {
        double s = 0;
        for (int t = 0; t < n; t++) if (p & (1u << t)) s += wgt[t];
        scored.push_back({s, p});
    }
    sort(scored.begin(), scored.end(),
         [](const auto& a, const auto& b) { return a.first > b.first; });
    // The caches describe this node's fixpoint; restore them after
    // each failed child (the child's propagation overwrote them).
    long long savedTotal[60];
    long long savedBlack[60][30];
    memcpy(savedTotal, lineTotal, sizeof(lineTotal));
    memcpy(savedBlack, lineBlack, sizeof(lineBlack));
    for (auto& [score, p] : scored) {
        auto g2 = g;
        for (int t = 0; t < n; t++) {
            int v = (p & (1u << t)) ? 1 : 0;
            if (isRow) g2[idx][t] = (int8_t)v;
            else g2[t][idx] = (int8_t)v;
        }
        if (search(g2, bestLine)) { g = g2; return true; }
        memcpy(lineTotal, savedTotal, sizeof(lineTotal));
        memcpy(lineBlack, savedBlack, sizeof(lineBlack));
    }
    return false;
}

int main() {
    freopen("nonogram.in", "r", stdin);
    freopen("nonogram.out", "w", stdout);
    if (scanf("%d %d", &R, &C) != 2) return 0;
    rowClues.assign(R, {});
    colClues.assign(C, {});
    for (int i = 0; i < R; i++) {
        int k; scanf("%d", &k);
        rowClues[i].resize(k);
        for (int t = 0; t < k; t++) scanf("%d", &rowClues[i][t]);
    }
    for (int j = 0; j < C; j++) {
        int k; scanf("%d", &k);
        colClues[j].resize(k);
        for (int t = 0; t < k; t++) scanf("%d", &colClues[j][t]);
    }
    vector<vector<int8_t>> g(R, vector<int8_t>(C, -1));
    search(g, -1);
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) putchar(g[i][j] == 1 ? '1' : '0');
        putchar('\n');
    }
    return 0;
}
