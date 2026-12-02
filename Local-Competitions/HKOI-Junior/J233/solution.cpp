// J233 Mechanical Grid: sort the 2 x N grid (values 1..2N) with
// subgrid rotations. A rotation "until it fits back" reverses a 1 x k
// segment, swaps a 2 x 1 column, rotates a 2 x 2 block 90 degrees, and
// turns a 2 x k block by 180 degrees. Construction (at most 3N
// operations, within the 70% scoring tier and usually the 100% tier):
// place values 1..N in increasing order -- value v is in the unplaced
// region; in row 1 at column c >= v, one row-1 reversal over [v, c]
// places it; in row 2 at column c, one row-2 reversal over the
// segment between c and v puts it at (2, v) and one column swap lifts
// it to (1, v). Row 1 is then exactly 1..N, row 2 holds {N+1..2N},
// and each remaining value is placed with one row-2 reversal.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<vector<int>> a(3, vector<int>(N + 1));
	for (int j = 1; j <= N; j++) cin >> a[1][j];
	for (int j = 1; j <= N; j++) cin >> a[2][j];
	vector<array<int, 4>> ops;
	auto posOf = [&](int v) {
		for (int r = 1; r <= 2; r++) for (int j = 1; j <= N; j++) if (a[r][j] == v) return pair<int, int>{r, j};
		return pair<int, int>{-1, -1};
	};
	auto reverseRow = [&](int r, int l, int rr) {
		if (l >= rr) return;
		reverse(a[r].begin() + l, a[r].begin() + rr + 1);
		ops.push_back({r, l, r, rr});
	};
	auto swapColumn = [&](int j) {
		swap(a[1][j], a[2][j]);
		ops.push_back({1, j, 2, j});
	};
	for (int v = 1; v <= N; v++) {
		auto [r, c] = posOf(v);
		if (r == 1 && c == v) continue;
		if (r == 1) {
			reverseRow(1, v, c);
		} else {
			// bring v to (2, v), then lift it
			reverseRow(2, min(c, v), max(c, v));
			swapColumn(v);
		}
	}
	for (int v = N + 1; v <= 2 * N; v++) {
		int target = v - N;
		auto [r, c] = posOf(v);
		// v is guaranteed to be in row 2
		if (c != target) reverseRow(2, min(c, target), max(c, target));
	}
	cout << ops.size() << "\n";
	for (auto& op : ops) cout << op[0] << ' ' << op[1] << ' ' << op[2] << ' ' << op[3] << "\n";
	return 0;
}
