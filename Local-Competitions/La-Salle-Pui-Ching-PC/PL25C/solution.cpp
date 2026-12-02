#include <bits/stdc++.h>
using namespace std;

// PL25C Copper Mining. For 3 terminals on an unweighted grid the
// minimum Steiner tree has min over all cells v of
// dist(v, t1) + dist(v, t2) + dist(v, t3) edges (Manhattan
// distances): any connected set has a branch point attaining at
// least this bound, and shortest paths from an optimal v attain
// it. Mark one shortest path from the best v to each terminal.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<string> g(N);
    for (int i = 0; i < N; i++) cin >> g[i];
    vector<pair<int,int>> t;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (g[i][j] == 'X') t.push_back({i, j});
    auto dist = [&](pair<int,int> a, pair<int,int> b) {
        return abs(a.first - b.first) + abs(a.second - b.second);
    };
    pair<int,int> best = t[0];
    int bestVal = INT_MAX;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            int v = dist({i, j}, t[0]) + dist({i, j}, t[1]) + dist({i, j}, t[2]);
            if (v < bestVal) { bestVal = v; best = {i, j}; }
        }
    // walk from best to each terminal: rows first, then columns
    for (auto term : t) {
        int r = best.first, c = best.second;
        while (r != term.first) {
            if (g[r][c] == '.') g[r][c] = '*';
            r += (term.first > r) ? 1 : -1;
        }
        while (c != term.second) {
            if (g[r][c] == '.') g[r][c] = '*';
            c += (term.second > c) ? 1 : -1;
        }
    }
    for (auto &row : g) cout << row << "\n";
    return 0;
}
