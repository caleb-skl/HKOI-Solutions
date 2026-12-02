// J213 Paint the Wall: paint exactly N of the R x C cells black so
// as to maximise the number of neighbouring pairs with different
// colours. The grid graph is bipartite under chessboard colouring.
// An optimal set is part-aligned: if N fits in one part, take its N
// highest-degree cells (no two are adjacent, so every edge at a
// black cell differs); if N exceeds a part, take the whole part
// plus the lowest-degree cells of the other part (the differing
// pairs are then all edges minus the degrees of those extra cells).
// The better of the two orientations is output. (Verified against
// brute force on all grids up to 3x4 and on 4x4, for every N.)
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int R, C, N;
	if (!(cin >> R >> C >> N)) return 0;
	struct Cell { int x, y, deg; };
	vector<Cell> part[2];
	for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) {
		int deg = (i > 0) + (i < R - 1) + (j > 0) + (j < C - 1);
		part[(i + j) % 2].push_back({i, j, deg});
	}
	long long E = (long long)R * (C - 1) + (long long)(R - 1) * C;
	auto solve = [&](int p, vector<vector<int>>& grid) -> long long {
		auto& P = part[p];
		auto& Q = part[p ^ 1];
		grid.assign(R, vector<int>(C, 0));
		if (N <= (int)P.size()) {
			vector<Cell> v = P;
			sort(v.begin(), v.end(), [](const Cell& a, const Cell& b) { return a.deg > b.deg; });
			long long val = 0;
			for (int i = 0; i < N; i++) { grid[v[i].x][v[i].y] = 1; val += v[i].deg; }
			return val;
		}
		for (auto& c : P) grid[c.x][c.y] = 1;
		vector<Cell> v = Q;
		sort(v.begin(), v.end(), [](const Cell& a, const Cell& b) { return a.deg < b.deg; });
		long long sub = 0;
		for (int i = 0; i < N - (int)P.size(); i++) { grid[v[i].x][v[i].y] = 1; sub += v[i].deg; }
		return E - sub;
	};
	vector<vector<int>> g0, g1;
	long long v0 = solve(0, g0), v1 = solve(1, g1);
	auto& g = (v0 >= v1) ? g0 : g1;
	for (int i = 0; i < R; i++) {
		for (int j = 0; j < C; j++) cout << g[i][j];
		cout << "\n";
	}
	return 0;
}
