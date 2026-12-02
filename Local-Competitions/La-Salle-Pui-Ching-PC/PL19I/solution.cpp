// PL19I - Ice-cream Sampler
// The counter is a 6 x 20 grid (columns 0..5, rows 0..19);
// the 100 flavours sit in the 48 perimeter cells (corner
// cells hold 4 flavours, other flavour cells hold 2), the
// Order point is cell (0, 7) and the Pick Up point is cell
// (0, 12). The interior is walkable, so distances are
// Manhattan. Layout (read from the statement diagram and
// verified against both samples): flavour numbers run up
// the left column from (0, 6), across the top row, down
// the right column, across the bottom row, and back up the
// left column to (0, 8), skipping the Order and Pick Up
// cells. With at most 10 distinct cells to visit, a
// Held-Karp DP over subsets gives the shortest route from
// Order through all of them to Pick Up.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	// Build flavour -> cell coordinates by walking the ring.
	int fx[101], fy[101];
	int f = 1;
	auto put = [&](int x, int y, int cnt) {
		for (int i = 0; i < cnt; i++) { fx[f] = x; fy[f] = y; f++; }
	};
	for (int y = 6; y >= 1; y--) put(0, y, 2);   // 1..12 up the left column
	put(0, 0, 4);                                 // 13..16 corner
	for (int x = 1; x <= 4; x++) put(x, 0, 2);    // 17..24 top row
	put(5, 0, 4);                                 // 25..28 corner
	for (int y = 1; y <= 18; y++) put(5, y, 2);   // 29..64 right column
	put(5, 19, 4);                                // 65..68 corner
	for (int x = 4; x >= 1; x--) put(x, 19, 2);   // 69..76 bottom row
	put(0, 19, 4);                                // 77..80 corner
	for (int y = 18; y >= 13; y--) put(0, y, 2);  // 81..92 left column
	// row 12 is Pick Up (skipped)
	for (int y = 11; y >= 8; y--) put(0, y, 2);   // 93..100 left column
	// row 7 is Order (skipped)
	const int OX = 0, OY = 7, PX = 0, PY = 12;
	vector<int> want;
	for (int i = 0; i < 10; i++) {
		int v; if (!(cin >> v)) return 0;
		want.push_back(v);
	}
	sort(want.begin(), want.end());
	want.erase(unique(want.begin(), want.end()), want.end());
	int n = (int)want.size();
	vector<int> cx(n), cy(n);
	for (int i = 0; i < n; i++) { cx[i] = fx[want[i]]; cy[i] = fy[want[i]]; }
	// flavours in the same cell collapse to one stop
	vector<pair<int, int>> cells;
	for (int i = 0; i < n; i++) cells.push_back({cx[i], cy[i]});
	sort(cells.begin(), cells.end());
	cells.erase(unique(cells.begin(), cells.end()), cells.end());
	int m = (int)cells.size();
	auto dist = [&](pair<int, int> a, pair<int, int> b) {
		return abs(a.first - b.first) + abs(a.second - b.second);
	};
	const int INF = 1e9;
	int FULL = 1 << m;
	vector<vector<int>> dp(FULL, vector<int>(m, INF));
	pair<int, int> start = {OX, OY}, goal = {PX, PY};
	for (int i = 0; i < m; i++) dp[1 << i][i] = dist(start, cells[i]);
	for (int mask = 0; mask < FULL; mask++) {
		for (int i = 0; i < m; i++) {
			if (!(mask & (1 << i)) || dp[mask][i] == INF) continue;
			for (int j = 0; j < m; j++) {
				if (mask & (1 << j)) continue;
				int nm = mask | (1 << j);
				dp[nm][j] = min(dp[nm][j], dp[mask][i] + dist(cells[i], cells[j]));
			}
		}
	}
	int ans = INF;
	for (int i = 0; i < m; i++) ans = min(ans, dp[FULL - 1][i] + dist(cells[i], goal));
	cout << ans << "\n";
	return 0;
}
