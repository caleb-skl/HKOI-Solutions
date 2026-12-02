// S034 Largest Continuous Region
// The region selected by reference point q is the connected
// component (4-directional) of q within the set of pixels whose
// value differs from g(q) by at most gcritical - the statement's
// figure pins this connected reading (its best region has size 66,
// not the 67 pixels merely in range). The region depends only on
// the reference VALUE v, so for every distinct value v with
// |v - g(pgiven)| <= gcritical, compute the component of pgiven
// within S_v = {p : |g(p) - v| <= gcritical}; the answer is the
// largest such component, and among all reference cells attaining
// it (the cells of the best components) the smallest row, then
// smallest column.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int M, N, gc;
	if (!(cin >> M >> N >> gc)) return 0;
	vector<vector<int>> g(M, vector<int>(N));
	for (int i = 0; i < M; i++)
		for (int j = 0; j < N; j++) cin >> g[i][j];
	int pr, pc;
	cin >> pr >> pc;
	--pr; --pc;
	int givenVal = g[pr][pc];
	// distinct values present
	bool present[201] = {};
	for (auto &row : g) for (int v : row) present[v] = true;
	const int di[4] = {-1, 1, 0, 0}, dj[4] = {0, 0, -1, 1};
	int bestSize = -1, bestR = INT_MAX, bestC = INT_MAX;
	vector<vector<char>> vis(M, vector<char>(N));
	vector<pair<int, int>> stack;
	for (int v = 0; v <= 200; v++) {
		if (!present[v]) continue;
		if (abs(v - givenVal) > gc) continue; // pgiven not in S_v
		// component of pgiven in S_v
		for (auto &row : vis) fill(row.begin(), row.end(), 0);
		stack.clear();
		stack.push_back({pr, pc});
		vis[pr][pc] = 1;
		vector<pair<int, int>> comp;
		while (!stack.empty()) {
			auto [i, j] = stack.back(); stack.pop_back();
			comp.push_back({i, j});
			for (int t = 0; t < 4; t++) {
				int ni = i + di[t], nj = j + dj[t];
				if (ni < 0 || ni >= M || nj < 0 || nj >= N || vis[ni][nj]) continue;
				if (abs(g[ni][nj] - v) > gc) continue;
				vis[ni][nj] = 1;
				stack.push_back({ni, nj});
			}
		}
		int sz = (int)comp.size();
		if (sz < bestSize) continue;
		// smallest reference cell in this component: the reference
		// point's own value must be v, so only cells with g == v count
		int mr = INT_MAX, mc = INT_MAX;
		for (auto &cell : comp) {
			if (g[cell.first][cell.second] != v) continue;
			if (cell.first < mr || (cell.first == mr && cell.second < mc)) {
				mr = cell.first; mc = cell.second;
			}
		}
		if (mr == INT_MAX) continue; // no cell of value v in this component: no valid reference point
		if (sz > bestSize || mr < bestR || (mr == bestR && mc < bestC)) {
			bestSize = sz; bestR = mr; bestC = mc;
		}
	}
	cout << bestR + 1 << ' ' << bestC + 1 << ' ' << bestSize << "\n";
	return 0;
}
