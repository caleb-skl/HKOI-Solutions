#include <bits/stdc++.h>
using namespace std;

// NP1703 Chessboard. Dijkstra over states (x, y, c): standing on
// cell (x, y) whose current colour is c. Originally coloured
// cells have a fixed colour; an uncoloured cell can only be
// stood on via magic, with the temporary colour chosen equal to
// the colour of the cell you came from (any other choice is
// dominated: it costs at least as much entering and at least as
// much leaving). From an originally coloured cell you may step
// to a coloured neighbour (cost 0/1 by colour match) or spend 2
// to step onto an uncoloured neighbour; from a temporary cell
// magic is unavailable, so only coloured neighbours are allowed.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("chess.in", "r", stdin)) return 0;
    if (!freopen("chess.out", "w", stdout)) return 0;
    int m, n;
    if (!(cin >> m >> n)) return 0;
    vector<vector<int>> col(m, vector<int>(m, -1));
    for (int i = 0; i < n; i++) {
        int x, y, c; cin >> x >> y >> c;
        --x; --y;
        col[x][y] = c;
    }
    const int INF = 1e9;
    if (col[0][0] == -1) { cout << -1 << '\n'; return 0; }
    static int dist[100][100][2];
    for (int i = 0; i < m; i++)
        for (int j = 0; j < m; j++)
            dist[i][j][0] = dist[i][j][1] = INF;
    using Node = tuple<int,int,int,int>; // dist, x, y, c
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    dist[0][0][col[0][0]] = 0;
    pq.push({0, 0, 0, col[0][0]});
    const int dx[4] = {1, -1, 0, 0}, dy[4] = {0, 0, 1, -1};
    while (!pq.empty()) {
        auto [d, x, y, c] = pq.top(); pq.pop();
        if (d != dist[x][y][c]) continue;
        bool onOriginal = col[x][y] != -1;
        for (int dir = 0; dir < 4; dir++) {
            int nx = x + dx[dir], ny = y + dy[dir];
            if (nx < 0 || ny < 0 || nx >= m || ny >= m) continue;
            if (col[nx][ny] != -1) {
                int nc = col[nx][ny];
                int nd = d + (nc != c ? 1 : 0);
                if (nd < dist[nx][ny][nc]) {
                    dist[nx][ny][nc] = nd;
                    pq.push({nd, nx, ny, nc});
                }
            } else if (onOriginal) {
                int nd = d + 2;
                if (nd < dist[nx][ny][c]) {
                    dist[nx][ny][c] = nd;
                    pq.push({nd, nx, ny, c});
                }
            }
        }
    }
    int ans = min(dist[m - 1][m - 1][0], dist[m - 1][m - 1][1]);
    cout << (ans >= INF ? -1 : ans) << '\n';
    return 0;
}
