#include <bits/stdc++.h>
using namespace std;

// PC2315: find a walk of length exactly S from (1,1) to
// the golem, moving to an adjacent free cell every second
// and never reversing the previous move; or report NO.
// Small grids are solved exactly by DP over (time, state)
// where a state is (cell, incoming direction). Otherwise:
// forward BFS distances dist0 and reverse BFS distances
// distT (to the golem) over the state graph. Any walk of
// length S passes through a state s with
// dist0(s) + distT(s) <= S; if equality holds for some s
// the two shortest legs give the walk directly. Otherwise
// the slack is padded at a state s carrying a 4-cycle
// (a unit square in one of the two orientations whose
// traversal ends with the state's incoming direction),
// with a 6-cycle or a 3-step detour supplying a +2 when
// the slack is 2 mod 4.

int R, C, S;
int Rg, Cg;
bool blocked[1005][1005];
const int dr[4] = {-1, 1, 0, 0};
const int dc[4] = {0, 0, -1, 1};
const char dch[4] = {'U', 'D', 'L', 'R'};
int revd(int d) { return d ^ 1; }
bool inside(int r, int c) { return r >= 1 && r <= R && c >= 1 && c <= C && !blocked[r][c]; }

#ifndef SMALL_DP_LIMIT
#define SMALL_DP_LIMIT 30
#endif

int nstates;
int stateCell(int id) { return (id - 1) / 4; }
int stateDir(int id) { return (id - 1) % 4; }
int cellIdx(int r, int c) { return (r - 1) * C + (c - 1); }
int stateId(int r, int c, int d) { return 1 + cellIdx(r, c) * 4 + d; }

vector<int> dist0v, par0;
vector<char> par0Move;
void bfsForward() {
    nstates = 1 + R * C * 4;
    dist0v.assign(nstates, -1);
    par0.assign(nstates, -2);
    par0Move.assign(nstates, 0);
    queue<int> q;
    dist0v[0] = 0;
    q.push(0);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        int r, c, ind;
        if (u == 0) { r = 1; c = 1; ind = -1; }
        else { int cell = stateCell(u); r = cell / C + 1; c = cell % C + 1; ind = stateDir(u); }
        for (int m = 0; m < 4; m++) {
            if (ind != -1 && m == revd(ind)) continue;
            int nr = r + dr[m], nc = c + dc[m];
            if (!inside(nr, nc)) continue;
            int v = stateId(nr, nc, m);
            if (dist0v[v] == -1) {
                dist0v[v] = dist0v[u] + 1;
                par0[v] = u;
                par0Move[v] = (char)m;
                q.push(v);
            }
        }
    }
}

vector<int> distTv, nxtT;
void bfsReverse() {
    distTv.assign(nstates, -1);
    nxtT.assign(nstates, -2);
    queue<int> q;
    for (int d = 0; d < 4; d++) {
        int v = stateId(Rg, Cg, d);
        distTv[v] = 0;
        q.push(v);
    }
    while (!q.empty()) {
        int v = q.front(); q.pop();
        int cell = stateCell(v);
        int r = cell / C + 1, c = cell % C + 1, d = stateDir(v);
        int pr = r - dr[d], pc = c - dc[d];
        if (!inside(pr, pc)) continue;
        for (int dp = 0; dp < 4; dp++) {
            if (dp == revd(d)) continue;
            int u = stateId(pr, pc, dp);
            if (distTv[u] == -1) {
                distTv[u] = distTv[v] + 1;
                nxtT[u] = v;
                q.push(u);
            }
        }
    }
}

vector<int> prefixMoves(int s) {
    vector<int> mv;
    for (int u = s; u != 0; u = par0[u]) mv.push_back((int)par0Move[u]);
    reverse(mv.begin(), mv.end());
    return mv;
}
vector<int> suffixMoves(int s) {
    vector<int> mv;
    for (int u = s; distTv[u] > 0; u = nxtT[u]) mv.push_back(stateDir(nxtT[u]));
    return mv;
}

// 4-cycle at state (r, c, d): the two unit squares whose
// traversal ends at the cell with last move d.
bool pumpCycle(int r, int c, int d, vector<int>& cyc) {
    // candidates: {cells to check (3 pairs), move sequence}
    struct Cand { int cells[3][2]; int mv[4]; };
    vector<Cand> cands;
    if (d == 0) {  // U
        cands.push_back({{{0, 1}, {1, 1}, {1, 0}}, {3, 1, 2, 0}});
        cands.push_back({{{1, 0}, {1, -1}, {0, -1}}, {2, 1, 3, 0}});
    } else if (d == 3) {  // R
        cands.push_back({{{1, 0}, {1, -1}, {0, -1}}, {1, 2, 0, 3}});
        cands.push_back({{{-1, 0}, {-1, -1}, {0, -1}}, {0, 2, 1, 3}});
    } else if (d == 1) {  // D
        cands.push_back({{{0, -1}, {-1, -1}, {-1, 0}}, {2, 0, 3, 1}});
        cands.push_back({{{0, 1}, {-1, 1}, {-1, 0}}, {3, 0, 2, 1}});
    } else {  // L
        cands.push_back({{{-1, 0}, {-1, 1}, {0, 1}}, {0, 3, 1, 2}});
        cands.push_back({{{1, 0}, {1, 1}, {0, 1}}, {1, 3, 0, 2}});
    }
    for (auto& cd : cands) {
        bool ok = true;
        for (auto& p : cd.cells) if (!inside(r + p[0], c + p[1])) { ok = false; break; }
        if (ok) { cyc.assign(cd.mv, cd.mv + 4); return true; }
    }
    return false;
}

// local DFS for a closed walk of length len at (sr, sc)
// starting with incoming direction inDir and ending with
// last move == inDir (state-preserving).
bool dfsCycleRec(int sr, int sc, int len, int depth, int r, int c, int lastDir, vector<int>& path) {
    if (depth == len) return r == sr && c == sc;
    for (int m = 0; m < 4; m++) {
        if (m == revd(lastDir)) continue;
        int nr = r + dr[m], nc = c + dc[m];
        if (!inside(nr, nc)) continue;
        int rem = len - depth - 1;
        int distBack = abs(nr - sr) + abs(nc - sc);
        if (distBack > rem || ((rem - distBack) & 1)) continue;
        if (depth == len - 1 && m != lastDir && len > 0) {
            // last move must equal the state's incoming dir;
            // that is enforced at depth == len by checking
            // path.back() below instead
        }
        path.push_back(m);
        if (dfsCycleRec(sr, sc, len, depth + 1, nr, nc, m, path)) return true;
        path.pop_back();
    }
    return false;
}
bool findCycle6(int r, int c, int inDir, vector<int>& cyc) {
    vector<int> path;
    // enumerate with the constraint that the final move equals inDir:
    // run DFS and filter
    function<bool(int, int, int)> rec = [&](int rr, int cc, int lastDir) -> bool {
        int depth = (int)path.size();
        if (depth == 6) return rr == r && cc == c && lastDir == inDir;
        for (int m = 0; m < 4; m++) {
            if (lastDir != -1 && m == revd(lastDir)) continue;
            if (depth == 5 && m != inDir) continue;
            int nr = rr + dr[m], nc = cc + dc[m];
            if (!inside(nr, nc)) continue;
            int rem = 6 - depth - 1;
            int distBack = abs(nr - r) + abs(nc - c);
            if (distBack > rem || ((rem - distBack) & 1)) continue;
            path.push_back(m);
            if (rec(nr, nc, m)) return true;
            path.pop_back();
        }
        return false;
    };
    if (rec(r, c, inDir)) { cyc = path; return true; }
    return false;
}

struct Det { int j; vector<int> repl; };
// find +2 detours (replace move j, 1-based, by 3 moves) on a walk
vector<Det> findDetours(const vector<int>& moves) {
    int L = (int)moves.size();
    vector<pair<int,int>> cells = {{1, 1}};
    int r = 1, c = 1;
    for (int m : moves) { r += dr[m]; c += dc[m]; cells.push_back({r, c}); }
    vector<Det> out;
    for (int j = 1; j <= L; j++) {
        int X = moves[j - 1];
        int prevMove = (j >= 2) ? moves[j - 2] : -1;
        int nextMove = (j < L) ? moves[j] : -1;
        int ar = cells[j - 1].first, ac = cells[j - 1].second;
        int br = cells[j].first, bc = cells[j].second;
        vector<array<int,3>> shapes;
        if (X == 3) shapes = {{1, 3, 0}, {0, 3, 1}};
        else if (X == 2) shapes = {{1, 2, 0}, {0, 2, 1}};
        else if (X == 1) shapes = {{3, 1, 2}, {2, 1, 3}};
        else shapes = {{3, 0, 2}, {2, 0, 3}};
        for (auto sh : shapes) {
            int a = sh[0], b = sh[1], cc = sh[2];
            if (prevMove != -1 && a == revd(prevMove)) continue;
            if (nextMove != -1 && cc == revd(nextMove)) continue;
            int r1 = ar + dr[a], c1 = ac + dc[a];
            int r2 = r1 + dr[b], c2 = c1 + dc[b];
            if (!inside(r1, c1) || !inside(r2, c2)) continue;
            if (r2 != br + dr[a] || c2 != bc + dc[a]) continue;
            out.push_back({j, {a, b, cc}});
            break;
        }
    }
    return out;
}

bool simulate(const vector<int>& moves) {
    if ((int)moves.size() != S) return false;
    int r = 1, c = 1, last = -1;
    for (int m : moves) {
        if (last != -1 && m == revd(last)) return false;
        r += dr[m]; c += dc[m];
        if (!inside(r, c)) return false;
        last = m;
    }
    return r == Rg && c == Cg;
}

bool printYes(const vector<int>& moves) {
    if (!simulate(moves)) return false;
    cout << "YES\n";
    for (int m : moves) cout << dch[m];
    cout << "\n";
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int B;
    if (!(cin >> R >> C >> S)) return 0;
    cin >> Rg >> Cg;
    cin >> B;
    memset(blocked, 0, sizeof(blocked));
    if (B == 1) { int ro, co; cin >> ro >> co; blocked[ro][co] = true; }
    if ( ((Rg + Cg) & 1) != (S & 1) ) { cout << "NO\n"; return 0; }

    if (R * C <= SMALL_DP_LIMIT) {
        nstates = 1 + R * C * 4;
        vector<vector<int>> par(S + 1, vector<int>(nstates, -2));
        vector<vector<char>> parMove(S + 1, vector<char>(nstates, 0));
        vector<char> cur(nstates, 0), nxt(nstates, 0);
        cur[0] = 1;
        par[0][0] = -1;
        for (int t = 0; t < S; t++) {
            fill(nxt.begin(), nxt.end(), 0);
            for (int u = 0; u < nstates; u++) if (cur[u]) {
                int r, c, ind;
                if (u == 0) { r = 1; c = 1; ind = -1; }
                else { int cell = stateCell(u); r = cell / C + 1; c = cell % C + 1; ind = stateDir(u); }
                for (int m = 0; m < 4; m++) {
                    if (ind != -1 && m == revd(ind)) continue;
                    int nr = r + dr[m], nc = c + dc[m];
                    if (!inside(nr, nc)) continue;
                    int v = stateId(nr, nc, m);
                    if (!nxt[v]) { nxt[v] = 1; par[t + 1][v] = u; parMove[t + 1][v] = (char)m; }
                }
            }
            cur = nxt;
        }
        int end = -1;
        for (int d = 0; d < 4; d++) {
            int v = stateId(Rg, Cg, d);
            if (cur[v]) { end = v; break; }
        }
        if (end == -1) { cout << "NO\n"; return 0; }
        vector<int> mv;
        int u = end;
        for (int t = S; t >= 1; t--) { mv.push_back((int)parMove[t][u]); u = par[t][u]; }
        reverse(mv.begin(), mv.end());
        cout << "YES\n";
        for (int m : mv) cout << dch[m];
        cout << "\n";
        return 0;
    }

    bfsForward();
    bfsReverse();
    // Phase A: a state whose two shortest legs already total S
    // Phase B/C/D: pumpable states by slack residue
    int bestA = -1;
    struct CandS { int s; int base; };
    vector<CandS> mod0, mod2;
    for (int s = 1; s < nstates; s++) {
        if (dist0v[s] < 0 || distTv[s] < 0) continue;
        int base = dist0v[s] + distTv[s];
        if (base > S) continue;
        if (base == S) { bestA = s; break; }
        int slack = S - base;
        if (slack % 4 == 0) mod0.push_back({s, base});
        else if (slack % 4 == 2) mod2.push_back({s, base});
    }
    if (bestA != -1) {
        vector<int> mv = prefixMoves(bestA);
        vector<int> suf = suffixMoves(bestA);
        mv.insert(mv.end(), suf.begin(), suf.end());
        if (printYes(mv)) return 0;
    }
    // Phase B: pumps only
    for (auto& cs : mod0) {
        int s = cs.s;
        int cell = stateCell(s);
        int r = cell / C + 1, c = cell % C + 1, d = stateDir(s);
        vector<int> cyc;
        if (!pumpCycle(r, c, d, cyc)) continue;
        vector<int> mv = prefixMoves(s);
        int times = (S - cs.base) / 4;
        for (int t = 0; t < times; t++) mv.insert(mv.end(), cyc.begin(), cyc.end());
        vector<int> suf = suffixMoves(s);
        mv.insert(mv.end(), suf.begin(), suf.end());
        if (printYes(mv)) return 0;
    }
    // Phase C: one 6-cycle + pumps; Phase D: one detour + pumps
    for (auto& cs : mod2) {
        int s = cs.s;
        int cell = stateCell(s);
        int r = cell / C + 1, c = cell % C + 1, d = stateDir(s);
        vector<int> cyc;
        if (!pumpCycle(r, c, d, cyc)) continue;
        int slack = S - cs.base;
        if (slack >= 6) {
            vector<int> cyc6;
            if (findCycle6(r, c, d, cyc6)) {
                vector<int> mv = prefixMoves(s);
                mv.insert(mv.end(), cyc6.begin(), cyc6.end());
                int times = (slack - 6) / 4;
                for (int t = 0; t < times; t++) mv.insert(mv.end(), cyc.begin(), cyc.end());
                vector<int> suf = suffixMoves(s);
                mv.insert(mv.end(), suf.begin(), suf.end());
                if (printYes(mv)) return 0;
            }
        }
        // detour on the combined base walk, not at the pump state's arrival move
        {
            vector<int> base = prefixMoves(s);
            vector<int> suf = suffixMoves(s);
            base.insert(base.end(), suf.begin(), suf.end());
            auto dets = findDetours(base);
            int pumpArrivalMove = dist0v[s];  // 1-based index of the move arriving at s
            for (auto& det : dets) {
                if (det.j == pumpArrivalMove) continue;
                vector<int> mv = base;
                mv.erase(mv.begin() + det.j - 1);
                mv.insert(mv.begin() + det.j - 1, det.repl.begin(), det.repl.end());
                // insert pumps at state s: its position shifts if the detour is before it
                int pos = dist0v[s] + (det.j < pumpArrivalMove ? 2 : 0);
                vector<int> ins;
                int times = (slack - 2) / 4;
                for (int t = 0; t < times; t++) ins.insert(ins.end(), cyc.begin(), cyc.end());
                mv.insert(mv.begin() + pos, ins.begin(), ins.end());
                if (printYes(mv)) return 0;
            }
        }
    }
    // Phase E: plain shortest path with detour-only padding of 2
    {
        int end = -1, best = INT_MAX;
        for (int d = 0; d < 4; d++) {
            int v = stateId(Rg, Cg, d);
            if (dist0v[v] != -1 && dist0v[v] < best) { best = dist0v[v]; end = v; }
        }
        if (end != -1 && best == S - 2) {
            vector<int> base = prefixMoves(end);
            auto dets = findDetours(base);
            for (auto& det : dets) {
                vector<int> mv = base;
                mv.erase(mv.begin() + det.j - 1);
                mv.insert(mv.begin() + det.j - 1, det.repl.begin(), det.repl.end());
                if (printYes(mv)) return 0;
            }
        }
    }
    cout << "NO\n";
    return 0;
}
