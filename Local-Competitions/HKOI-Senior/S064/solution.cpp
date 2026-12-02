// S064 Tappy Game
// Tetrominoes (shapes below are (row, col) cells, converted from
// the statement figure's (x, y) coordinates - cross-checked: type 4
// at rotation 90 is a top row of 3 with one atom below the right
// end, type 7 is the upright T, type 3 at rotation 270 matches the
// statement's Figure 4). Each piece falls rigidly from the top at
// the given leftmost column; when it lands, its four atoms detach
// and fall individually (atoms of earlier pieces do not move);
// then all full rows clear simultaneously and the rows above drop
// rigidly, with no further settling.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M, K;
	if (!(cin >> N >> M >> K)) return 0;
	// base shapes as (row, col)
	vector<vector<pair<int, int>>> shapes = {
		{},
		{{0,0},{0,1},{1,0},{1,1}},          // 1: 2x2 square
		{{0,0},{1,0},{2,0},{3,0}},          // 2: vertical bar
		{{0,0},{0,1},{1,1},{2,1}},          // 3
		{{0,0},{0,1},{1,0},{2,0}},          // 4
		{{0,1},{1,0},{1,1},{2,0}},          // 5
		{{0,0},{1,0},{1,1},{2,1}},          // 6
		{{0,1},{1,0},{1,1},{1,2}},          // 7: upright T
	};
	auto rotateCW = [](vector<pair<int, int>> cells) {
		int H = 0;
		for (auto &c : cells) H = max(H, c.first + 1);
		vector<pair<int, int>> out;
		for (auto &c : cells) out.push_back({c.second, H - 1 - c.first});
		int minR = INT_MAX, minC = INT_MAX;
		for (auto &c : out) { minR = min(minR, c.first); minC = min(minC, c.second); }
		for (auto &c : out) { c.first -= minR; c.second -= minC; }
		return out;
	};
	vector<string> grid(M, string(N, '.'));
	for (int i = 0; i < K; i++) {
		int t, r, p;
		cin >> t >> r >> p;
		auto cells = shapes[t];
		for (int s = 0; s < (r / 90) % 4; s++) cells = rotateCW(cells);
		// rigid fall from the top; atom columns are (p-1) + col
		int drop = 0;
		auto blocked = [&](int d) {
			for (auto &c : cells) {
				int nr = c.first + d + 1, nc = (p - 1) + c.second;
				if (nr >= M || grid[nr][nc] == 'x') return true;
			}
			return false;
		};
		while (!blocked(drop)) drop++;
		vector<pair<int, int>> landed;
		for (auto &c : cells) landed.push_back({c.first + drop, (p - 1) + c.second});
		// atoms detach and fall individually, bottom-most first
		sort(landed.begin(), landed.end(), [](auto &a, auto &b) { return a.first > b.first; });
		for (auto &c : landed) {
			int nr = c.first;
			while (nr + 1 < M && grid[nr + 1][c.second] == '.') nr++;
			grid[nr][c.second] = 'x';
		}
		// clear full rows simultaneously; rows above drop rigidly
		vector<string> ng;
		int cleared = 0;
		for (int row = M - 1; row >= 0; row--) {
			if (grid[row] == string(N, 'x')) cleared++;
			else ng.push_back(grid[row]);
		}
		reverse(ng.begin(), ng.end());
		grid.assign(M, string(N, '.'));
		for (int row = 0; row < (int)ng.size(); row++) grid[M - (int)ng.size() + row] = ng[row];
		(void)cleared;
	}
	for (auto &row : grid) cout << row << "\n";
	return 0;
}
