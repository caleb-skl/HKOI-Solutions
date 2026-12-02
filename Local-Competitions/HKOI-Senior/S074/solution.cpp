// S074 Meet in the Middle
// The rescue team follows a shortest E-X path, and the COW team
// backtracks from X. They can safely retrace exactly the common
// suffix of all shortest paths: starting at X, repeatedly move to
// the unique DAG predecessor (a neighbour with distE one smaller)
// while it is unique; the first cell with zero or several
// predecessors ends the safe chain. (Sample 2: the shortest paths
// share a common prefix near E, but X has two predecessors, so the
// team cannot move at all.) The answer is the end of that chain -
// the safe cell nearest to E.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int M, N;
	if (!(cin >> M >> N)) return 0;
	vector<string> g(M);
	for (int i = 0; i < M; i++) cin >> g[i];
	pair<int, int> E{-1, -1}, X{-1, -1};
	for (int i = 0; i < M; i++)
		for (int j = 0; j < N; j++) {
			if (g[i][j] == 'E') E = {i, j};
			if (g[i][j] == 'X') X = {i, j};
		}
	vector<int> dE(M * N, -1);
	queue<pair<int, int>> q;
	dE[E.first * N + E.second] = 0;
	q.push(E);
	const int di[4] = {-1, 1, 0, 0}, dj[4] = {0, 0, -1, 1};
	while (!q.empty()) {
		auto [i, j] = q.front(); q.pop();
		for (int t = 0; t < 4; t++) {
			int ni = i + di[t], nj = j + dj[t];
			if (ni < 0 || ni >= M || nj < 0 || nj >= N) continue;
			if (g[ni][nj] == '#' || dE[ni * N + nj] != -1) continue;
			dE[ni * N + nj] = dE[i * N + j] + 1;
			q.push({ni, nj});
		}
	}
	pair<int, int> cur = X;
	if (dE[X.first * N + X.second] >= 0) {
		while (true) {
			int d = dE[cur.first * N + cur.second];
			if (d == 0) break;
			pair<int, int> pred{-1, -1};
			int cnt = 0;
			for (int t = 0; t < 4; t++) {
				int ni = cur.first + di[t], nj = cur.second + dj[t];
				if (ni < 0 || ni >= M || nj < 0 || nj >= N) continue;
				if (dE[ni * N + nj] == d - 1) { pred = {ni, nj}; cnt++; }
			}
			if (cnt != 1) break;
			cur = pred;
		}
	}
	g[cur.first][cur.second] = '*';
	for (auto &row : g) cout << row << "\n";
	return 0;
}
