// T022 Bomber Man: shortest path from (1,1) to (n,m) in a grid where
// entering a wall cell consumes one bomb (at most b <= 2). BFS over
// (row, col, bombs used) with parent tracking.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int b, n, m;
	if (!(cin >> b >> n >> m)) return 0;
	vector<string> g(n);
	for (int i = 0; i < n; i++) cin >> g[i];
	struct Node { int r, c, u; };
	vector<vector<array<int, 3>>> dist(n, vector<array<int, 3>>(m));
	vector<vector<array<tuple<int, int, int>, 3>>> par(n, vector<array<tuple<int, int, int>, 3>>(m));
	for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) dist[i][j].fill(-1);
	queue<Node> q;
	dist[0][0][0] = 0;
	par[0][0][0] = {-1, -1, -1};
	q.push({0, 0, 0});
	const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
	while (!q.empty()) {
		Node cur = q.front(); q.pop();
		for (int d = 0; d < 4; d++) {
			int nr = cur.r + dr[d], nc = cur.c + dc[d];
			if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;
			int nu = cur.u + (g[nr][nc] == '1' ? 1 : 0);
			if (nu > b || dist[nr][nc][nu] != -1) continue;
			dist[nr][nc][nu] = dist[cur.r][cur.c][cur.u] + 1;
			par[nr][nc][nu] = {cur.r, cur.c, cur.u};
			q.push({nr, nc, nu});
		}
	}
	int bu = -1, bd = INT_MAX;
	for (int u = 0; u <= b; u++) if (dist[n - 1][m - 1][u] != -1 && dist[n - 1][m - 1][u] < bd) {
		bd = dist[n - 1][m - 1][u]; bu = u;
	}
	if (bu == -1) { cout << -1 << "\n"; return 0; } // unreachable (not expected in tests)
	vector<pair<int, int>> path;
	int r = n - 1, c = m - 1, u = bu;
	while (r != -1) {
		path.push_back({r + 1, c + 1});
		auto [pr, pc, pu] = par[r][c][u];
		r = pr; c = pc; u = pu;
	}
	reverse(path.begin(), path.end());
	cout << bd << "\n";
	for (auto& p : path) cout << p.first << ' ' << p.second << "\n";
	return 0;
}
