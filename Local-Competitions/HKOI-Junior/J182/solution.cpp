// J182 Rope: cover every uncoloured cell exactly once with
// vertex-disjoint paths (ropes), using at most N + 1 ropes for full
// marks. Take the boustrophedon (snake) Hamiltonian path of the
// whole grid -- row 1 left to right, row 2 right to left, and so
// on -- and cut it at the black cells. Removing N cells from a path
// leaves at most N + 1 white segments, and each segment is a valid
// rope in snake order.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int R, C, N;
	if (!(cin >> R >> C >> N)) return 0;
	vector<vector<int>> black(R, vector<int>(C, 0));
	for (int i = 0; i < N; i++) {
		int x, y;
		cin >> x >> y;
		black[x - 1][y - 1] = 1;
	}
	vector<pair<int, int>> snake;
	for (int r = 0; r < R; r++) {
		if (r % 2 == 0) for (int c = 0; c < C; c++) snake.push_back({r, c});
		else for (int c = C - 1; c >= 0; c--) snake.push_back({r, c});
	}
	vector<vector<pair<int, int>>> ropes;
	vector<pair<int, int>> cur;
	for (auto& cell : snake) {
		if (black[cell.first][cell.second]) {
			if (!cur.empty()) { ropes.push_back(cur); cur.clear(); }
		} else cur.push_back(cell);
	}
	if (!cur.empty()) ropes.push_back(cur);
	cout << ropes.size() << "\n";
	for (auto& rope : ropes) {
		cout << rope.size() << "\n";
		for (auto& cell : rope) cout << cell.first + 1 << ' ' << cell.second + 1 << "\n";
	}
	return 0;
}
