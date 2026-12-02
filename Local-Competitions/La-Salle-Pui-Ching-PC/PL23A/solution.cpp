// PL23A - Always Right
// BFS on the state space (cell, facing). A move steps one cell
// forward (the cell in front must not be a wall) and optionally also
// turns 90 degrees right as part of the same move. Turning left or
// turning in place is impossible. The answer is the distance to the
// first state whose cell is E, or -1.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<string> g(N);
    for (int i = 0; i < N; i++) cin >> g[i];
    char dc;
    if (!(cin >> dc)) return 0;
    // directions: 0 = U, 1 = R, 2 = D, 3 = L (right turn = +1 mod 4)
    const int dr[4] = {-1, 0, 1, 0};
    const int dc_[4] = {0, 1, 0, -1};
    int d0 = (dc == 'U' ? 0 : dc == 'R' ? 1 : dc == 'D' ? 2 : 3);
    int sr = -1, sc = -1, er = -1, ec = -1;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++) {
            if (g[i][j] == 'S') { sr = i; sc = j; }
            if (g[i][j] == 'E') { er = i; ec = j; }
        }
    vector<int> dist((size_t)N * M * 4, -1);
    auto idx = [&](int r, int c, int d) { return ((size_t)r * M + c) * 4 + d; };
    queue<tuple<int, int, int>> q;
    dist[idx(sr, sc, d0)] = 0;
    q.emplace(sr, sc, d0);
    while (!q.empty()) {
        auto [r, c, d] = q.front(); q.pop();
        int cur = dist[idx(r, c, d)];
        int nr = r + dr[d], nc = c + dc_[d];
        if (nr < 0 || nr >= N || nc < 0 || nc >= M || g[nr][nc] == '#') continue;
        for (int nd : {d, (d + 1) & 3}) {
            if (dist[idx(nr, nc, nd)] < 0) {
                dist[idx(nr, nc, nd)] = cur + 1;
                q.emplace(nr, nc, nd);
            }
        }
    }
    int ans = -1;
    for (int d = 0; d < 4; d++) {
        int v = dist[idx(er, ec, d)];
        if (v >= 0 && (ans < 0 || v < ans)) ans = v;
    }
    cout << ans << "\n";
    return 0;
}
