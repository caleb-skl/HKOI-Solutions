// S191 Unstoppable Onslaught
// Sion moves only up/right from (1,1) to (R,C). Place the fewest new
// obstacles so the nexus becomes unreachable.
// Key facts:
//  * Blocking both first-step cells (1,2) and (2,1) always works, so the
//    answer is 0, 1 or 2.
//  * Every monotone path visits exactly one cell on each diagonal
//    x + y = k. A single cell v separates start from target iff v lies on
//    some start-target path and is the UNIQUE such cell on its diagonal:
//    any other usable cell on the same diagonal would give a path
//    avoiding v, and if v is unique, every path is forced through it.
// So: compute A[v] = reachable from (1,1), B[v] = can reach (R,C) (both by
// DP in diagonal order). If the target is unreachable, answer 0. Else if
// some diagonal strictly between start and target has exactly one cell
// with A && B, answer 1 (place it). Else answer 2: place (1,2) and (2,1)
// (the earlier cases rule out every situation where one of them is
// missing, blocked or insufficient).
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int R, C, N;
	if (!(cin >> R >> C >> N)) return 0;
	vector<char> obs((size_t)R * C, 0);
	auto id = [&](int x, int y) { return (size_t)(x - 1) * C + (y - 1); }; // 1-indexed cells
	for (int i = 0; i < N; i++) {
		int x, y;
		cin >> x >> y;
		obs[id(x, y)] = 1;
	}
	vector<char> A((size_t)R * C, 0), B((size_t)R * C, 0);
	for (int x = 1; x <= R; x++) {
		for (int y = 1; y <= C; y++) {
			size_t v = id(x, y);
			if (obs[v]) continue;
			if (x == 1 && y == 1) { A[v] = 1; continue; }
			A[v] = (x > 1 && A[id(x - 1, y)]) || (y > 1 && A[id(x, y - 1)]);
		}
	}
	for (int x = R; x >= 1; x--) {
		for (int y = C; y >= 1; y--) {
			size_t v = id(x, y);
			if (obs[v]) continue;
			if (x == R && y == C) { B[v] = 1; continue; }
			B[v] = (x < R && B[id(x + 1, y)]) || (y < C && B[id(x, y + 1)]);
		}
	}
	if (!A[id(R, C)]) {
		cout << 0 << "\n";
		return 0;
	}
	// Count usable (A && B) cells per diagonal k = x + y.
	vector<int> cnt(R + C + 1, 0);
	vector<pair<int,int>> uniq(R + C + 1, {-1, -1});
	for (int x = 1; x <= R; x++) {
		for (int y = 1; y <= C; y++) {
			size_t v = id(x, y);
			if (A[v] && B[v]) {
				cnt[x + y]++;
				uniq[x + y] = {x, y};
			}
		}
	}
	for (int k = 3; k < R + C; k++) {
		if (cnt[k] == 1) {
			cout << 1 << "\n" << uniq[k].first << ' ' << uniq[k].second << "\n";
			return 0;
		}
	}
	// Answer 2: block both first-step cells.
	cout << 2 << "\n1 2\n2 1\n";
	return 0;
}
