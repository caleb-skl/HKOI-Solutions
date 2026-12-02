// J044 Amazing Robot: a command that bumps into an obstacle
// or the wall is a no-op, so a shortest command sequence never
// contains one -- it is exactly a shortest grid path from
// (1,1) to (P,P) avoiding obstacles, found by BFS. (Obstacles
// are pairwise non-adjacent, even diagonally, so the target is
// always reachable.)
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int P;
	if (!(cin >> P)) return 0;
	int Q;
	cin >> Q;
	vector<vector<int>> blocked(P, vector<int>(P, 0));
	for (int i = 0; i < Q; i++) {
		int x, y;
		cin >> x >> y;
		blocked[x - 1][y - 1] = 1;
	}
	vector<vector<int>> dist(P, vector<int>(P, -1));
	vector<vector<int>> par(P, vector<int>(P, -1));
	const int dr[4] = {-1, 1, 0, 0};
	const int dc[4] = {0, 0, 1, -1};
	const char ch[4] = {'N', 'S', 'E', 'W'};
	queue<pair<int, int>> qq;
	dist[0][0] = 0;
	qq.push({0, 0});
	while (!qq.empty()) {
		auto [r, c] = qq.front();
		qq.pop();
		if (r == P - 1 && c == P - 1) break;
		for (int d = 0; d < 4; d++) {
			int nr = r + dr[d], nc = c + dc[d];
			if (nr < 0 || nr >= P || nc < 0 || nc >= P) continue;
			if (blocked[nr][nc] || dist[nr][nc] != -1) continue;
			dist[nr][nc] = dist[r][c] + 1;
			par[nr][nc] = d;
			qq.push({nr, nc});
		}
	}
	int K = dist[P - 1][P - 1];
	cout << K << "\n";
	string seq;
	int r = P - 1, c = P - 1;
	while (!(r == 0 && c == 0)) {
		int d = par[r][c];
		seq.push_back(ch[d]);
		r -= dr[d];
		c -= dc[d];
	}
	reverse(seq.begin(), seq.end());
	for (char cmd : seq) cout << cmd << "\n";
	return 0;
}
