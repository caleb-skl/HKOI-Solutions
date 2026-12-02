// T041 Amazing Robot II: BFS over (row, col, direction); M = step forward
// (if the target cell is inside and not a wall), T = turn right.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<string> g(N);
	for (int i = 0; i < N; i++) cin >> g[i];
	char dc;
	cin >> dc;
	int sr = -1, sc = -1, tr = -1, tc = -1;
	for (int i = 0; i < N; i++)
		for (int j = 0; j < N; j++) {
			if (g[i][j] == 'B') { sr = i; sc = j; }
			if (g[i][j] == 'A') { tr = i; tc = j; }
		}
	// directions: 0=N, 1=E, 2=S, 3=W (T turns right: d -> (d+1)%4)
	int d0 = (dc == 'N' ? 0 : dc == 'E' ? 1 : dc == 'S' ? 2 : 3);
	const int dr[4] = {-1, 0, 1, 0}, dcol[4] = {0, 1, 0, -1};
	static int dist[15][15][4];
	memset(dist, -1, sizeof(dist));
	queue<tuple<int, int, int>> q;
	dist[sr][sc][d0] = 0;
	q.push({sr, sc, d0});
	while (!q.empty()) {
		auto [r, c, d] = q.front(); q.pop();
		int cur = dist[r][c][d];
		if (r == tr && c == tc) { cout << cur << "\n"; return 0; }
		int nd = (d + 1) % 4;
		if (dist[r][c][nd] < 0) { dist[r][c][nd] = cur + 1; q.push({r, c, nd}); }
		int nr = r + dr[d], nc = c + dcol[d];
		if (nr >= 0 && nr < N && nc >= 0 && nc < N && g[nr][nc] != '1' && dist[nr][nc][d] < 0) {
			dist[nr][nc][d] = cur + 1;
			q.push({nr, nc, d});
		}
	}
	cout << -1 << "\n";
	return 0;
}
