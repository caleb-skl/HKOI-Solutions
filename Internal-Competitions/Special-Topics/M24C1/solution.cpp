// M24C1 Legendary Dango Maker - heuristic solver.
// Reads a grid (R C, then R lines of P/W/G), prints the grid
// with the middle cell of every chosen stick replaced by
// | - \ / according to direction. A stick is three consecutive
// cells in one of the 4 directions whose middle is W and whose
// ends are one P and one G. Sticks must be cell-disjoint.
// Method: randomised greedy restarts, then local improvement
// with 1->2 and 2->3 ejection moves until the time budget ends.
#include <bits/stdc++.h>
using namespace std;

int R, C;
vector<string> g;
struct Stick { int cell[3]; int mid; char ch; };
vector<Stick> sticks;
vector<vector<int>> cellSticks; // sticks touching each cell
vector<char> used;              // cell occupied
vector<char> inSet;             // stick chosen
vector<int> chosen;             // list of chosen stick ids
mt19937 rng(20261130);
double TIME_BUDGET = 100.0;
chrono::steady_clock::time_point T0;
bool timeUp() {
    return chrono::duration<double>(chrono::steady_clock::now() - T0).count() > TIME_BUDGET;
}

int greedy(const vector<int>& order) {
    fill(used.begin(), used.end(), 0);
    fill(inSet.begin(), inSet.end(), 0);
    chosen.clear();
    int cnt = 0;
    for (int id : order) {
        const Stick& s = sticks[id];
        if (!used[s.cell[0]] && !used[s.cell[1]] && !used[s.cell[2]]) {
            used[s.cell[0]] = used[s.cell[1]] = used[s.cell[2]] = 1;
            inSet[id] = 1;
            chosen.push_back(id);
            cnt++;
        }
    }
    return cnt;
}

// Try to add stick `cand` plus possibly one more, ejecting the
// (<=2) chosen sticks it conflicts with. Returns net gain if a
// strictly improving move was applied (state updated), else -1.
int tryEject(int cand, int maxConf) {
    const Stick& s = sticks[cand];
    int conf[3]; int nc = 0;
    for (int t = 0; t < 3; t++) {
        int cell = s.cell[t];
        if (!used[cell]) continue;
        // find chosen stick using this cell
        for (int sid : cellSticks[cell]) if (inSet[sid]) {
            bool seen = false;
            for (int q = 0; q < nc; q++) if (conf[q] == sid) seen = true;
            if (!seen) { if (nc >= 3) return -1; conf[nc++] = sid; }
            break;
        }
    }
    if (nc == 0 || nc > maxConf) return -1;
    // remove conflicts, add cand
    for (int q = 0; q < nc; q++) {
        inSet[conf[q]] = 0;
        for (int t = 0; t < 3; t++) used[sticks[conf[q]].cell[t]] = 0;
    }
    inSet[cand] = 1;
    for (int t = 0; t < 3; t++) used[s.cell[t]] = 1;
    int gained = 1;
    // greedily refill from the freed cells' neighbourhood
    vector<int> frontier;
    for (int q = 0; q < nc; q++)
        for (int t = 0; t < 3; t++)
            for (int sid : cellSticks[sticks[conf[q]].cell[t]])
                if (!inSet[sid]) frontier.push_back(sid);
    shuffle(frontier.begin(), frontier.end(), rng);
    for (int sid : frontier) {
        if (gained > nc) break;
        const Stick& s2 = sticks[sid];
        if (!used[s2.cell[0]] && !used[s2.cell[1]] && !used[s2.cell[2]]) {
            inSet[sid] = 1;
            used[s2.cell[0]] = used[s2.cell[1]] = used[s2.cell[2]] = 1;
            gained++;
        }
    }
    if (gained > nc) {
        // rebuild chosen list lazily by caller if needed; just count
        return gained - nc;
    }
    // revert
    inSet[cand] = 0;
    for (int t = 0; t < 3; t++) used[s.cell[t]] = 0;
    // remove any refilled
    for (int sid : frontier) if (inSet[sid]) {
        inSet[sid] = 0;
        for (int t = 0; t < 3; t++) used[sticks[sid].cell[t]] = 0;
    }
    for (int q = 0; q < nc; q++) {
        inSet[conf[q]] = 1;
        for (int t = 0; t < 3; t++) used[sticks[conf[q]].cell[t]] = 1;
    }
    return -1;
}

int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (argc > 1) TIME_BUDGET = atof(argv[1]);
    T0 = chrono::steady_clock::now();
    if (!(cin >> R >> C)) return 0;
    g.resize(R);
    for (int i = 0; i < R; i++) cin >> g[i];
    const int dr[4] = {1, 0, 1, 1};
    const int dc[4] = {0, 1, 1, -1};
    const char dch[4] = {'|', '-', '\\', '/'};
    cellSticks.assign(R * C, {});
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {
            if (g[r][c] != 'W') continue;
            for (int d = 0; d < 4; d++) {
                int r1 = r - dr[d], c1 = c - dc[d], r2 = r + dr[d], c2 = c + dc[d];
                if (r1 < 0 || r1 >= R || c1 < 0 || c1 >= C || r2 < 0 || r2 >= R || c2 < 0 || c2 >= C) continue;
                char a = g[r1][c1], b = g[r2][c2];
                if (!((a == 'P' && b == 'G') || (a == 'G' && b == 'P'))) continue;
                Stick s;
                s.cell[0] = r1 * C + c1; s.cell[1] = r * C + c; s.cell[2] = r2 * C + c2;
                s.mid = r * C + c; s.ch = dch[d];
                int id = sticks.size();
                sticks.push_back(s);
                cellSticks[s.cell[0]].push_back(id);
                cellSticks[s.cell[1]].push_back(id);
                cellSticks[s.cell[2]].push_back(id);
            }
        }
    }
    used.assign(R * C, 0);
    inSet.assign(sticks.size(), 0);
    vector<int> order(sticks.size());
    iota(order.begin(), order.end(), 0);
    int best = 0;
    vector<char> bestSet;
    // Phase 1: randomised greedy restarts
    while (!timeUp()) {
        shuffle(order.begin(), order.end(), rng);
        int cnt = greedy(order);
        // Phase 2: ejection improvement
        bool improved = true;
        int rounds = 0;
        while (improved && rounds < 40 && !timeUp()) {
            improved = false; rounds++;
            vector<int> candIdx(sticks.size());
            iota(candIdx.begin(), candIdx.end(), 0);
            shuffle(candIdx.begin(), candIdx.end(), rng);
            for (int id : candIdx) {
                if (inSet[id]) continue;
                int gain = tryEject(id, 2);
                if (gain > 0) { cnt += gain; improved = true; }
            }
        }
        if (cnt > best) {
            best = cnt;
            bestSet = inSet;
            cerr << "new best: " << best << " sticks at "
                 << chrono::duration<double>(chrono::steady_clock::now() - T0).count() << "s\n";
        }
    }
    // output
    vector<string> out = g;
    int finalCnt = 0;
    for (size_t i = 0; i < sticks.size(); i++) if (bestSet[i]) {
        int mid = sticks[i].mid;
        out[mid / C][mid % C] = sticks[i].ch;
        finalCnt++;
    }
    cerr << "final: " << finalCnt << " sticks\n";
    for (auto& row : out) cout << row << '\n';
    return 0;
}
