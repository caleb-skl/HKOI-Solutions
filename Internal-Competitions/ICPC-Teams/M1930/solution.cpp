// M1930 Conveyor Belt
// In any valid assignment, the item's walk from (1, 1) to the
// endpoint E is a simple path whose every step leaves a cell
// through its own direction; conversely, given such a path we
// can point the path's unset cells along the path and set all
// other unset cells arbitrarily. So BFS over cells, where
// leaving cell u toward an adjacent cell v is allowed iff u
// is '?' or u's fixed direction points to v, decides
// feasibility and yields the path.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<string> g(2);
    cin >> g[0] >> g[1];
    auto inside = [&](int r, int c) { return r >= 0 && r < 2 && c >= 0 && c < N; };
    // Direction characters indexed 0..3: up, down, left, right.
    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};
    const char dch[4] = {'^', 'v', '<', '>'};
    auto dirOf = [&](char ch) {
        for (int d = 0; d < 4; d++) if (dch[d] == ch) return d;
        return -1;
    };
    vector<vector<int>> par(2, vector<int>(N, -1));  // parent direction index (from parent to cell)
    queue<pair<int,int>> q;
    par[0][0] = -2;
    q.push({0, 0});
    bool found = false;
    while (!q.empty() && !found) {
        auto [r, c] = q.front(); q.pop();
        if (r == 1 && c == N - 1) { found = true; break; }
        int fixed = dirOf(g[r][c]);
        for (int d = 0; d < 4; d++) {
            if (g[r][c] != '?' && fixed != d) continue;  // fixed cell: only its own direction
            int nr = r + dr[d], nc = c + dc[d];
            if (!inside(nr, nc) || par[nr][nc] != -1) continue;
            par[nr][nc] = d;
            q.push({nr, nc});
            if (nr == 1 && nc == N - 1) { found = true; break; }
        }
    }
    if (!found) {
        cout << "Impossible\n";
        return 0;
    }
    // Point unset cells on the path along it; others arbitrarily.
    vector<string> out = g;
    int r = 1, c = N - 1;
    while (!(r == 0 && c == 0)) {
        int d = par[r][c];
        int pr = r - dr[d], pc = c - dc[d];
        if (out[pr][pc] == '?') out[pr][pc] = dch[d];
        r = pr; c = pc;
    }
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < N; j++)
            if (out[i][j] == '?') out[i][j] = '>';
    cout << out[0] << "\n" << out[1] << "\n";
    return 0;
}
