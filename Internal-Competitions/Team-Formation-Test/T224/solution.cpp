// T224 Paint the Ceiling - output-only solver.
// Engine A: recursive rectangle painting with background colour
//   solve(R, bg): paint region R correctly given it currently shows bg.
//   Options: whole-paint R with a frequent colour c then solve the parts
//   with bg=c; or split R and solve the parts with bg unchanged.
// Engine B: reverse greedy - repeatedly resolve a largest monochromatic
//   rectangle of not-yet-resolved cells (anytime, capped at K ops).
// Engine C: exact strange-printer DP for 1-row cases with few runs.
// Every candidate output is simulated exactly; the best score wins.
#include <bits/stdc++.h>
using namespace std;

struct Op { int r1, c1, r2, c2; char col; }; // 0-indexed inclusive

static int N, M;
static vector<string> G;      // target
static long long Kglob;

// ---------- simulation (reverse, with finalised mask) ----------
vector<string> simulate(const vector<Op>& ops) {
    vector<string> cur(N, string(M, '.'));
    vector<vector<char>> fin(N, vector<char>(M, 0));
    for (int i = (int)ops.size() - 1; i >= 0; i--) {
        const Op& op = ops[i];
        for (int r = op.r1; r <= op.r2; r++)
            for (int c = op.c1; c <= op.c2; c++)
                if (!fin[r][c]) { fin[r][c] = 1; cur[r][c] = op.col; }
    }
    return cur;
}
double scoreOf(const vector<Op>& ops, long long& matchOut) {
    auto cur = simulate(ops);
    long long match = 0;
    for (int r = 0; r < N; r++)
        for (int c = 0; c < M; c++) if (cur[r][c] == G[r][c]) match++;
    matchOut = match;
    double p = (double)match / ((double)N * M);
    return 100.0 * (1.0 - sqrt(max(0.0, 1.0 - p * p)));
}

// ---------- Engine A ----------
struct SolverA {
    vector<string> g;
    int gn = 0, gm = 0;
    struct Key {
        int r1, c1, r2, c2; int bg;
        bool operator==(const Key& o) const { return r1==o.r1&&c1==o.c1&&r2==o.r2&&c2==o.c2&&bg==o.bg; }
    };
    struct KeyHash { size_t operator()(Key const& k) const noexcept {
        size_t h = k.r1 * 1000003ULL ^ k.c1 * 9176ULL ^ k.r2 * 131ULL ^ k.c2 * 17ULL ^ (k.bg + 65);
        return h; } };
    struct Choice { int type; int a, b; char col; }; // type 0: none/uniform, 1: whole+split, 2: split; a: cut pos, b: orient(0=h,1=v)
    unordered_map<Key, int, KeyHash> memo;
    unordered_map<Key, Choice, KeyHash> choice;
    long long nodeBudget = 4000000;
    long long nodes = 0;
    bool overBudget = false;

    // scan region: returns true if uniform; fills hist; also majority colour
    bool scan(int r1, int c1, int r2, int c2, int hist[256], char& uniformCol) {
        memset(hist, 0, sizeof(int) * 256);
        char first = g[r1][c1];
        bool uni = true;
        for (int r = r1; r <= r2; r++) {
            const string& row = g[r];
            for (int c = c1; c <= c2; c++) {
                hist[(unsigned char)row[c]]++;
                if (row[c] != first) uni = false;
            }
        }
        uniformCol = first;
        return uni;
    }
    int solve(int r1, int c1, int r2, int c2, int bg, bool allowWhole) {
        if (r1 > r2 || c1 > c2) return 0;
        Key key{r1, c1, r2, c2, bg};
        auto it = memo.find(key);
        if (it != memo.end()) return it->second;
        if (++nodes > nodeBudget) overBudget = true;
        int hist[256]; char uni;
        bool isUni = scan(r1, c1, r2, c2, hist, uni);
        int area = (r2 - r1 + 1) * (c2 - c1 + 1);
        int result;
        Choice ch{0, 0, 0, 0};
        if (hist[bg] == area) {
            result = 0; ch = {0, 0, 0, 0};
        } else if (isUni) {
            result = 1; ch = {0, 0, 0, uni};
        } else if (overBudget || area <= 2) {
            // greedy fallback: split at middle of longer side
            result = INT_MAX / 2;
            if (r2 > r1) { int mid = (r1 + r2) / 2; int v = solve(r1, c1, mid, c2, bg, true) + solve(mid + 1, c1, r2, c2, bg, true); if (v < result) { result = v; ch = {2, mid, 0, 0}; } }
            if (c2 > c1) { int mid = (c1 + c2) / 2; int v = solve(r1, c1, r2, mid, bg, true) + solve(r1, mid + 1, r2, c2, bg, true); if (v < result) { result = v; ch = {2, mid, 1, 0}; } }
            if (result >= INT_MAX / 2) { result = 1; ch = {0, 0, 0, uni}; } // paint whole with whatever (shouldn't happen)
        } else {
            result = INT_MAX / 2;
            // candidate cuts: best-continuity cut per orientation + middle
            vector<array<int,3>> cuts; // {orient, pos, score}
            bool scanCuts = area <= 2000000;
            // horizontal cuts (between r and r+1)
            if (r2 > r1) {
                int bestPos = -1, bestScore = -1;
                if (scanCuts) {
                    for (int r = r1; r < r2; r++) {
                        int sc = 0;
                        for (int c = c1; c <= c2; c++) if (g[r][c] == g[r + 1][c]) sc++;
                        if (sc > bestScore) { bestScore = sc; bestPos = r; }
                    }
                }
                if (bestPos >= 0) cuts.push_back({0, bestPos, bestScore});
                int mid = (r1 + r2) / 2; if (mid != bestPos) cuts.push_back({0, mid, 0});
            }
            if (c2 > c1) {
                int bestPos = -1, bestScore = -1;
                if (scanCuts) {
                    for (int c = c1; c < c2; c++) {
                        int sc = 0;
                        for (int r = r1; r <= r2; r++) if (g[r][c] == g[r][c + 1]) sc++;
                        if (sc > bestScore) { bestScore = sc; bestPos = c; }
                    }
                }
                if (bestPos >= 0) cuts.push_back({1, bestPos, bestScore});
                int mid = (c1 + c2) / 2; if (mid != bestPos) cuts.push_back({1, mid, 0});
            }
            if (area <= 700) {
                cuts.clear();
                for (int r = r1; r < r2; r++) cuts.push_back({0, r, 0});
                for (int c = c1; c < c2; c++) cuts.push_back({1, c, 0});
            }
            // split options with current bg
            for (auto& ct : cuts) {
                int v;
                if (ct[0] == 0) v = solve(r1, c1, ct[1], c2, bg, true) + solve(ct[1] + 1, c1, r2, c2, bg, true);
                else v = solve(r1, c1, r2, ct[1], bg, true) + solve(r1, ct[1] + 1, r2, c2, bg, true);
                if (v < result) { result = v; ch = {2, ct[1], ct[0], 0}; }
            }
            // whole-paint options: top colours (excluding bg)
            if (allowWhole) {
                vector<pair<int,int>> cols;
                for (int c = 0; c < 256; c++) if (hist[c] > 0 && c != bg) cols.push_back({hist[c], c});
                sort(cols.rbegin(), cols.rend());
                int tries = min<int>(cols.size(), area <= 700 ? (int)cols.size() : (area > 200000 ? 1 : 2));
                for (int i = 0; i < tries; i++) {
                    int col = cols[i].second;
                    // paint whole with col, then split-solve with bg=col
                    int sub = INT_MAX / 2; Choice subCh{2, 0, 0, 0};
                    for (auto& ct : cuts) {
                        int v;
                        if (ct[0] == 0) v = solve(r1, c1, ct[1], c2, col, true) + solve(ct[1] + 1, c1, r2, c2, col, true);
                        else v = solve(r1, c1, r2, ct[1], col, true) + solve(r1, ct[1] + 1, r2, c2, col, true);
                        if (v < sub) { sub = v; subCh = {2, ct[1], ct[0], 0}; }
                    }
                    // also possibly nothing more needed
                    if (hist[col] == area) sub = 0;
                    if (sub + 1 < result) { result = sub + 1; ch = {1, subCh.a, subCh.b, (char)col}; }
                }
            }
        }
        memo[key] = result;
        choice[key] = ch;
        return result;
    }
    void emit(int r1, int c1, int r2, int c2, int bg, vector<Op>& out) {
        if (r1 > r2 || c1 > c2) return;
        Key key{r1, c1, r2, c2, bg};
        auto it = choice.find(key);
        if (it == choice.end()) return;
        Choice ch = it->second;
        int hist[256]; char uni;
        scan(r1, c1, r2, c2, hist, uni);
        int area = (r2 - r1 + 1) * (c2 - c1 + 1);
        if (hist[bg] == area) return;
        if (ch.type == 0) { out.push_back({r1, c1, r2, c2, uni}); return; }
        if (ch.type == 1) {
            out.push_back({r1, c1, r2, c2, ch.col});
            // then the recorded split with bg = ch.col
            if (ch.b == 0) { emit(r1, c1, ch.a, c2, ch.col, out); emit(ch.a + 1, c1, r2, c2, ch.col, out); }
            else { emit(r1, c1, r2, ch.a, ch.col, out); emit(r1, ch.a + 1, r2, c2, ch.col, out); }
            return;
        }
        // split
        if (ch.b == 0) { emit(r1, c1, ch.a, c2, bg, out); emit(ch.a + 1, c1, r2, c2, bg, out); }
        else { emit(r1, c1, r2, ch.a, bg, out); emit(r1, ch.a + 1, r2, c2, bg, out); }
    }
};

// ---------- Engine B: reverse greedy ----------
vector<Op> engineB(long long Klim) {
    vector<string> cur = G;
    vector<vector<char>> done(N, vector<char>(M, 0));
    vector<Op> rev;
    vector<int> heights(M);
    while ((long long)rev.size() < Klim) {
        // find max-area monochromatic not-done rectangle via histogram per colour-run rows:
        // simpler: for each row band using runs: use histogram of "same colour & !done" heights per column,
        // but colour varies; do per-row run extension method:
        long long bestArea = 0; Op best{0,0,0,0,0};
        // For each cell as top-left going down: too slow. Use maximal rectangles from row runs:
        // For each pair (top row), accumulate column colours... O(N^2 M) too slow for big.
        // Histogram approach per colour: process each row as base; heights[c] = consecutive cells
        // in column c (ending at row r) with same colour as cur[r][c] and not done.
        fill(heights.begin(), heights.end(), 0);
        vector<int> st;
        for (int r = 0; r < N; r++) {
            for (int c = 0; c < M; c++) {
                if (done[r][c]) heights[c] = 0;
                else if (r > 0 && !done[r-1][c] && cur[r-1][c] == cur[r][c]) heights[c]++;
                else heights[c] = 1;
            }
            // largest rectangle in histogram, but rectangles must be monochromatic:
            // histogram bars have possibly different colours per column -> restrict:
            // group consecutive columns with equal cur[r][c]; within a group use stack.
            int c = 0;
            while (c < M) {
                if (done[r][c]) { c++; continue; }
                int c2 = c;
                while (c2 + 1 < M && !done[r][c2 + 1] && cur[r][c2 + 1] == cur[r][c]) c2++;
                // largest rectangle in heights[c..c2]
                st.clear();
                for (int i = c; i <= c2 + 1; i++) {
                    int h = (i == c2 + 1) ? 0 : heights[i];
                    while (!st.empty() && heights[st.back()] >= h) {
                        int hh = heights[st.back()]; st.pop_back();
                        int left = st.empty() ? c : st.back() + 1;
                        long long area = (long long)hh * (i - left);
                        if (area > bestArea && cur[r][c] != '.') {
                            bestArea = area;
                            best = {r - hh + 1, left, r, i - 1, cur[r][c]};
                        }
                    }
                    st.push_back(i);
                }
                c = c2 + 1;
            }
        }
        if (bestArea == 0) break;
        rev.push_back(best);
        for (int r = best.r1; r <= best.r2; r++)
            for (int cc = best.c1; cc <= best.c2; cc++) done[r][cc] = 1;
    }
    reverse(rev.begin(), rev.end());
    return rev;
}

// ---------- Engine C: exact strange printer for one row ----------
vector<Op> engineC() {
    // split row at '.' cells; per segment run-length encode and DP
    vector<Op> ops;
    const string& row = G[0];
    int i = 0;
    while (i < M) {
        if (row[i] == '.') { i++; continue; }
        int j = i;
        while (j < M && row[j] != '.') j++;
        // runs in [i, j)
        vector<int> rc, rl, rr; // colour, l, r per run
        for (int t = i; t < j; ) {
            int s = t;
            while (t < j && row[t] == row[s]) t++;
            rc.push_back(row[s]); rl.push_back(s); rr.push_back(t - 1);
        }
        int R = rc.size();
        if (R <= 3000) {
            // dp[l][r]: min turns to paint runs l..r (strange printer)
            vector<vector<int>> dp(R, vector<int>(R, 0));
            for (int t = 0; t < R; t++) dp[t][t] = 1;
            vector<vector<int>> posOf(256);
            for (int t = 0; t < R; t++) posOf[(unsigned char)rc[t]].push_back(t);
            for (int len = 2; len <= R; len++) {
                for (int l = 0; l + len - 1 < R; l++) {
                    int r = l + len - 1;
                    int best = dp[l][r - 1] + 1;
                    for (int k : posOf[(unsigned char)rc[r]]) {
                        if (k < l) continue;
                        if (k >= r) break;
                        best = min(best, dp[l][k] + (k + 1 <= r - 1 ? dp[k + 1][r - 1] : 0));
                    }
                    dp[l][r] = best;
                }
            }
            // emission mirroring the recurrence. emitExt(l, r, extR) paints
            // runs l..r with the op that paints run r stretched to end at
            // extR (>= rr[r]); emit(l, r) = emitExt with extR = rr[r].
            function<void(int,int,int)> emitExt = [&](int l, int r, int extR) {
                if (l > r) return;
                if (l == r) { ops.push_back({0, rl[l], 0, extR, (char)rc[l]}); return; }
                if (dp[l][r] == dp[l][r - 1] + 1) {
                    emitExt(l, r - 1, rr[r - 1]);
                    ops.push_back({0, rl[r], 0, extR, (char)rc[r]});
                    return;
                }
                for (int k = l; k < r; k++) if (rc[k] == rc[r]) {
                    int mid = (k + 1 <= r - 1) ? dp[k + 1][r - 1] : 0;
                    if (dp[l][r] == dp[l][k] + mid) {
                        emitExt(l, k, extR);          // paints run k stretched over run r
                        emitExt(k + 1, r - 1, rr[r - 1]); // middle painted on top
                        return;
                    }
                }
                // fallback (unreachable if dp consistent)
                emitExt(l, r - 1, rr[r - 1]);
                ops.push_back({0, rl[r], 0, extR, (char)rc[r]});
            };
            emitExt(0, R - 1, rr[R - 1]);
        } else {
            // greedy: paint each run separately (may exceed K; handled outside)
            for (int t = 0; t < R; t++) ops.push_back({0, rl[t], 0, rr[t], (char)rc[t]});
        }
        i = j;
    }
    return ops;
}

// Drop lowest-loss ops until size <= K. Loss of op i = cells whose final
// correct colour depends solely on op i (it is the last op covering the
// cell, its colour matches the target, and the op beneath differs).
vector<Op> reduceOps(vector<Op> ops, long long K) {
    vector<int> lastOp;
    vector<char> prevCol, hasPrev, seen;
    vector<long long> loss;
    while ((long long)ops.size() > K) {
        size_t cells = (size_t)N * M;
        lastOp.assign(cells, -1);
        prevCol.assign(cells, 0);
        hasPrev.assign(cells, 0);
        seen.assign(cells, 0);
        for (int i = (int)ops.size() - 1; i >= 0; i--) {
            const Op& op = ops[i];
            for (int r = op.r1; r <= op.r2; r++) for (int c = op.c1; c <= op.c2; c++) {
                size_t id = (size_t)r * M + c;
                if (!seen[id]) { seen[id] = 1; lastOp[id] = i; }
                else if (!hasPrev[id]) { hasPrev[id] = 1; prevCol[id] = op.col; }
            }
        }
        loss.assign(ops.size(), 0);
        for (int r = 0; r < N; r++) for (int c = 0; c < M; c++) {
            size_t id = (size_t)r * M + c;
            int i = lastOp[id];
            if (i < 0) continue;
            if (ops[i].col == G[r][c] && (!hasPrev[id] || prevCol[id] != G[r][c])) loss[i]++;
        }
        long long excess = (long long)ops.size() - K;
        if (excess > 500) {
            // batch-drop the lowest-loss half of the excess (approximate)
            vector<int> idx(ops.size());
            iota(idx.begin(), idx.end(), 0);
            nth_element(idx.begin(), idx.begin() + (size_t)(excess / 2), idx.end(), [&](int a, int b) { return loss[a] < loss[b]; });
            vector<char> drop(ops.size(), 0);
            for (long long t = 0; t < excess / 2; t++) drop[idx[t]] = 1;
            vector<Op> kept;
            for (int i = 0; i < (int)ops.size(); i++) if (!drop[i]) kept.push_back(ops[i]);
            ops = kept;
        } else {
            int worst = 0; long long bestLoss = LLONG_MAX;
            for (int i = 0; i < (int)ops.size(); i++) if (loss[i] < bestLoss) { bestLoss = loss[i]; worst = i; }
            ops.erase(ops.begin() + worst);
        }
    }
    return ops;
}

// remove ops that do not change the final picture, repeat
vector<Op> pruneRedundant(vector<Op> ops) {
    bool changed = true;
    while (changed) {
        changed = false;
        auto full = simulate(ops);
        for (size_t i = 0; i < ops.size(); i++) {
            vector<Op> trial = ops;
            trial.erase(trial.begin() + i);
            if (simulate(trial) == full) { ops = trial; changed = true; break; }
        }
    }
    return ops;
}

vector<Op> engineDBlocks, engineDGreedy;

// Engine D: single non-dot colour X. Candidates: whole-grid rectangle,
// positive-gain blocks, and a maximal-rectangle greedy (histogram candidates).
vector<Op> engineD(long long Klim, char X) {
    vector<Op> best;
    // whole-grid
    best.push_back({0, 0, N - 1, M - 1, X});
    // block candidates (paint blocks with positive gain in one op each)
    {
        int BS = 24;
        vector<Op> ops;
        for (int r0 = 0; r0 < N; r0 += BS) {
            int r1 = min(N - 1, r0 + BS - 1);
            for (int c0 = 0; c0 < M; c0 += BS) {
                int c1 = min(M - 1, c0 + BS - 1);
                int gain = 0;
                for (int r = r0; r <= r1; r++)
                    for (int c = c0; c <= c1; c++) gain += (G[r][c] == X) ? 1 : -1;
                if (gain > 0) ops.push_back({r0, c0, r1, c1, X});
            }
        }
        if ((long long)ops.size() <= Klim) {
            // blocks only help if they beat the single whole-grid op: compare via caller scoring
            vector<Op> cand = ops;
            cand.push_back({0, 0, N - 1, M - 1, X}); // will be scored as its own list below
            best = cand; // caller scores whole list; blocks+whole is wrong, so handle specially below
        }
        // store block list in a global-ish way: we return it as separate candidate via static
        engineDBlocks = ops;
    }
    // maximal-rectangle greedy
    vector<array<int,4>> cand;
    vector<int> h(M, 0);
    vector<int> st;
    vector<int> leftB(M), rightB(M);
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < M; c++) h[c] = (G[r][c] == X) ? h[c] + 1 : 0;
        st.clear();
        for (int c = 0; c < M; c++) {
            while (!st.empty() && h[st.back()] >= h[c]) st.pop_back();
            leftB[c] = st.empty() ? -1 : st.back();
            st.push_back(c);
        }
        st.clear();
        for (int c = M - 1; c >= 0; c--) {
            while (!st.empty() && h[st.back()] >= h[c]) st.pop_back();
            rightB[c] = st.empty() ? M : st.back();
            st.push_back(c);
        }
        for (int c = 0; c < M; c++) {
            if (h[c] == 0) continue;
            int w = rightB[c] - leftB[c] - 1;
            long long area = (long long)w * h[c];
            if (area >= 32) cand.push_back({r - h[c] + 1, leftB[c] + 1, r, rightB[c] - 1});
        }
    }
    sort(cand.begin(), cand.end(), [](const array<int,4>& A, const array<int,4>& B) {
        long long aA = (long long)(A[2] - A[0] + 1) * (A[3] - A[1] + 1);
        long long aB = (long long)(B[2] - B[0] + 1) * (B[3] - B[1] + 1);
        return aA > aB;
    });
    vector<char> covered((size_t)N * M, 0);
    vector<Op> ops;
    for (auto& rc : cand) {
        if ((long long)ops.size() >= Klim) break;
        long long gain = 0;
        for (int r = rc[0]; r <= rc[2]; r++) {
            const char* cov = &covered[(size_t)r * M];
            for (int c = rc[1]; c <= rc[3]; c++) if (!cov[c]) gain++;
        }
        if (gain <= 0) continue;
        // require the rectangle to still be mostly useful: gain at least 25% of area
        long long area = (long long)(rc[2] - rc[0] + 1) * (rc[3] - rc[1] + 1);
        if (gain * 4 < area) continue;
        for (int r = rc[0]; r <= rc[2]; r++)
            for (int c = rc[1]; c <= rc[3]; c++) covered[(size_t)r * M + c] = 1;
        ops.push_back({rc[0], rc[1], rc[2], rc[3], X});
    }
    engineDGreedy = ops;
    return best;
}

int main(int argc, char** argv) {
    string dir = argv[1];
    int tcFrom = argc > 2 ? atoi(argv[2]) : 1;
    int tcTo = argc > 3 ? atoi(argv[3]) : 10;
    for (int tc = tcFrom; tc <= tcTo; tc++) {
        string path = dir + "/ceiling" + to_string(tc) + ".in";
        ifstream in(path);
        if (!in) { printf("case %d: cannot open\n", tc); continue; }
        in >> N >> M >> Kglob;
        G.assign(N, "");
        for (int r = 0; r < N; r++) in >> G[r];
        struct Cand { string name; vector<Op> ops; };
        vector<Cand> cands;
        if (N == 1) {
            cands.push_back({"C", engineC()});
        }
        {
            SolverA sa;
            sa.g = G; sa.gn = N; sa.gm = M;
            sa.nodeBudget = (N * M > 2000000) ? 300000 : (N * M > 100000 ? 800000 : 4000000);
            int cnt = sa.solve(0, 0, N - 1, M - 1, '.', true);
            vector<Op> ops;
            sa.emit(0, 0, N - 1, M - 1, '.', ops);
            printf("case %d: engineA ops=%zu (dp %d, nodes %lld%s)\n", tc, ops.size(), cnt, sa.nodes, sa.overBudget ? " OVERBUDGET" : "");
            cands.push_back({"A", ops});
        }
        {
            // consecutive-run compression candidate
            vector<int> rs, re_, cs, ce_;
            for (int r = 0; r < N; ) { int r2 = r; while (r2 + 1 < N && G[r2 + 1] == G[r]) r2++; rs.push_back(r); re_.push_back(r2); r = r2 + 1; }
            for (int c = 0; c < M; ) { int c2 = c; while (c2 + 1 < M) { bool same = true; for (int r = 0; r < N; r++) if (G[r][c2 + 1] != G[r][c]) { same = false; break; } if (!same) break; c2++; } cs.push_back(c); ce_.push_back(c2); c = c2 + 1; }
            int cn = rs.size(), cm = cs.size();
            if ((long long)cn * cm < (long long)N * M && (long long)cn * cm <= 2000000) {
                vector<string> cg(cn, string(cm, ' '));
                for (int i = 0; i < cn; i++) for (int j = 0; j < cm; j++) cg[i][j] = G[rs[i]][cs[j]];
                SolverA sa;
                sa.g = cg; sa.gn = cn; sa.gm = cm;
                sa.nodeBudget = ((long long)cn * cm > 2000000) ? 300000 : ((long long)cn * cm > 100000 ? 800000 : 4000000);
                int cnt = sa.solve(0, 0, cn - 1, cm - 1, '.', true);
                vector<Op> cops;
                sa.emit(0, 0, cn - 1, cm - 1, '.', cops);
                vector<Op> ops;
                for (auto& op : cops) ops.push_back({rs[op.r1], cs[op.c1], re_[op.r2], ce_[op.c2], op.col});
                printf("case %d: engineAc (%dx%d) ops=%zu (dp %d, nodes %lld%s)\n", tc, cn, cm, ops.size(), cnt, sa.nodes, sa.overBudget ? " OVERBUDGET" : "");
                cands.push_back({"Ac", ops});
            }
        }
        if ((long long)N * M <= 250000) {
            cands.push_back({"B", engineB(Kglob)});
        }
        {
            bool seenC[256] = {};
            int distinct = 0; char theCol = 0;
            for (int r = 0; r < N; r++) for (int c = 0; c < M; c++) {
                unsigned char ch = G[r][c];
                if (ch != '.' && !seenC[ch]) { seenC[ch] = 1; distinct++; theCol = (char)ch; }
            }
            if (distinct == 1) {
                vector<Op> whole = engineD(Kglob, theCol);
                cands.push_back({"Dwhole", whole});
                if (!engineDBlocks.empty()) cands.push_back({"Dblocks", engineDBlocks});
                if (!engineDGreedy.empty()) cands.push_back({"Dgreedy", engineDGreedy});
            }
        }
        // evaluate
        string bestName; vector<Op> bestOps; double bestScore = -1; long long bestMatch = 0;
        for (auto& cd : cands) {
            auto ops = cd.ops;
            if ((long long)ops.size() > Kglob) {
                ops = reduceOps(ops, Kglob);
            }
            long long match;
            double sc = scoreOf(ops, match);
            printf("case %d: engine %s ops=%zu score=%.3f match=%lld/%lld\n", tc, cd.name.c_str(), ops.size(), sc, match, (long long)N * M);
            bool feasible = (long long)ops.size() <= Kglob;
            if (feasible && sc > bestScore) { bestScore = sc; bestOps = ops; bestName = cd.name; bestMatch = match; }
        }
        if (bestScore < 0) { printf("case %d: NO FEASIBLE CANDIDATE\n", tc); continue; }
        string outp = string("ceiling") + to_string(tc) + ".out";
        ofstream out(outp);
        out << bestOps.size() << "\n";
        for (auto& op : bestOps) out << op.r1 + 1 << ' ' << op.c1 + 1 << ' ' << op.r2 + 1 << ' ' << op.c2 + 1 << ' ' << op.col << "\n";
        printf("case %d: WROTE %s via %s score=%.3f\n", tc, outp.c_str(), bestName.c_str(), bestScore);
    }
    return 0;
}
