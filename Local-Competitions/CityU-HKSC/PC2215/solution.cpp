#include <bits/stdc++.h>
using namespace std;

// PC2215: R x C letter grid; walk 4-directionally at
// cost 1, or teleport at cost 0 to any cell with the
// same letter as the current cell, at most K times.
// A teleport preserves your letter and reaches its
// whole class, so consecutive teleports are useless,
// and each letter can be a teleport source at most
// once in an optimal path (repeating it reaches the
// same cells with more teleports used and no less
// time). Hence at most 26 teleports ever help.
// 0-1 BFS over (cell, teleports used), expanding each
// (letter, k) class at most once.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int R, C, K;
    if (!(cin >> R >> C >> K)) return 0;
    vector<string> g(R);
    for (int i = 0; i < R; i++) cin >> g[i];
    int N = R * C;
    auto id = [&](int r, int c) { return r * C + c; };
    vector<vector<int>> byLetter(26);
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) byLetter[g[r][c] - 'A'].push_back(id(r, c));
    int Kcap = min(K, 26);
    const int INF = 1e9;
    vector<vector<int>> dist(Kcap + 1, vector<int>(N, INF));
    deque<pair<int, int>> dq;  // (cell, k)
    dist[0][0] = 0;
    dq.emplace_front(0, 0);
    vector<vector<char>> expanded(Kcap + 1, vector<char>(26, 0));
    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};
    while (!dq.empty()) {
        auto [v, k] = dq.front();
        dq.pop_front();
        int d = dist[k][v];
        int r = v / C, c = v % C;
        // walk
        for (int dir = 0; dir < 4; dir++) {
            int nr = r + dr[dir], nc = c + dc[dir];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            int w = id(nr, nc);
            if (dist[k][w] > d + 1) {
                dist[k][w] = d + 1;
                dq.emplace_back(w, k);
            }
        }
        // teleport
        if (k < Kcap) {
            int L = g[r][c] - 'A';
            if (!expanded[k][L]) {
                expanded[k][L] = 1;
                for (int w : byLetter[L]) {
                    if (dist[k + 1][w] > d) {
                        dist[k + 1][w] = d;
                        dq.emplace_front(w, k + 1);
                    }
                }
            }
        }
    }
    int ans = INF;
    for (int k = 0; k <= Kcap; k++) ans = min(ans, dist[k][N - 1]);
    cout << ans << "\n";
    return 0;
}
