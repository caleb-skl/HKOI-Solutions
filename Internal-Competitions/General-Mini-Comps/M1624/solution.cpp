// M1624 Blendoku
// Place the given tiles into the "?" cells (the "F" cells are
// fixed) so that in every row and column the tile values,
// ignoring "." cells, form an arithmetic sequence.  A solution
// is guaranteed.  Backtracking search with propagation: any
// line containing two known values is fully determined (the
// difference must divide evenly over the index gap), which
// forces every remaining cell of that line; lines are
// rechecked to a fixpoint after every assignment.
#include <bits/stdc++.h>
using namespace std;

int N, M, E, F;
vector<string> g;
vector<vector<pair<int, int>>> lines;      // cells of each row/column line
vector<int> tileVals;
bool inTiles[205];
struct State {
    vector<vector<int>> val;               // 0 = unassigned (tile cells only)
    bool used[205];
};

bool propagate(State& st) {
    bool changed = true;
    while (changed) {
        changed = false;
        for (auto& line : lines) {
            int firstIdx = -1, secondIdx = -1, firstVal = 0, secondVal = 0;
            for (int k = 0; k < (int)line.size(); k++) {
                int v = st.val[line[k].first][line[k].second];
                if (v != 0) {
                    if (firstIdx == -1) { firstIdx = k; firstVal = v; }
                    else if (secondIdx == -1) { secondIdx = k; secondVal = v; break; }
                }
            }
            if (secondIdx == -1) continue;
            int di = secondIdx - firstIdx, dv = secondVal - firstVal;
            if (dv % di != 0) return false;
            int d = dv / di;
            if (d == 0 && line.size() > 1) return false; // values are distinct
            for (int k = 0; k < (int)line.size(); k++) {
                int need = firstVal + (k - firstIdx) * d;
                int x = line[k].first, y = line[k].second;
                if (st.val[x][y] == 0) {
                    if (need < 1 || need > 200 || st.used[need] || !inTiles[need]) return false;
                    st.val[x][y] = need;
                    st.used[need] = true;
                    changed = true;
                } else if (st.val[x][y] != need) return false;
            }
        }
    }
    return true;
}

bool dfs(State& st) {
    // pick an unassigned tile cell in a line with the most known cells
    int bx = -1, by = -1, bestScore = -1;
    vector<int> remaining;
    for (int v : tileVals) if (!st.used[v]) remaining.push_back(v);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++)
            if (g[i][j] != '.' && st.val[i][j] == 0) {
                int score = 0;
                for (int li : {i, N + j}) {
                    for (auto& c : lines[li]) if (st.val[c.first][c.second] != 0) score++;
                }
                if (score > bestScore) { bestScore = score; bx = i; by = j; }
            }
    if (bx == -1) return true;
    for (int v : remaining) {
        // quick filter: with any known cell in the same line, the
        // implied difference must be integral
        bool okv = true;
        for (int li : {bx, N + by}) {
            auto& line = lines[li];
            int myIdx = -1;
            for (int k = 0; k < (int)line.size(); k++) if (line[k].first == bx && line[k].second == by) myIdx = k;
            for (int k = 0; k < (int)line.size(); k++) {
                int kv = st.val[line[k].first][line[k].second];
                if (kv != 0 && k != myIdx) {
                    if ((v - kv) % (myIdx - k) != 0) { okv = false; break; }
                }
            }
            if (!okv) break;
        }
        if (!okv) continue;
        State ns = st;
        ns.val[bx][by] = v;
        ns.used[v] = true;
        if (propagate(ns) && dfs(ns)) { st = ns; return true; }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> N >> M >> E >> F)) return 0;
    g.resize(N);
    for (int i = 0; i < N; i++) cin >> g[i];
    vector<int> tiles(E);
    for (int i = 0; i < E; i++) cin >> tiles[i];
    tileVals = tiles;
    memset(inTiles, 0, sizeof(inTiles));
    for (int t : tiles) inTiles[t] = true;
    State st;
    st.val.assign(N, vector<int>(M, 0));
    memset(st.used, 0, sizeof(st.used));
    // mark fixed cells; their values are NOT in the tile list
    for (int i = 0; i < F; i++) {
        int X, Y, Z; cin >> X >> Y >> Z;
        st.val[X - 1][Y - 1] = Z;
        st.used[Z] = true;
    }
    // tiles are exactly the values not fixed; used[] tracks placed values:
    // reset: a value is "used" iff placed on the board.  Fixed are placed.
    // (tiles were never marked, so used[] is correct already.)
    lines.clear();
    for (int i = 0; i < N; i++) {
        vector<pair<int, int>> line;
        for (int j = 0; j < M; j++) if (g[i][j] != '.') line.push_back({i, j});
        lines.push_back(line);
    }
    for (int j = 0; j < M; j++) {
        vector<pair<int, int>> line;
        for (int i = 0; i < N; i++) if (g[i][j] != '.') line.push_back({i, j});
        lines.push_back(line);
    }
    if (propagate(st)) dfs(st);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (j) cout << ' ';
            cout << (g[i][j] == '.' ? 0 : st.val[i][j]);
        }
        cout << "\n";
    }
    return 0;
}
