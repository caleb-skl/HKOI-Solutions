// J254 Wandering Around the Garden: 2 x N ladder, at most two
// horizontal bush segments. A walk of length exactly T from (1,1) to
// (G,N), first visiting the target on move T, exists iff the target is
// not cut off (no column with both cells blocked), T >= shortest
// distance d, and T and d have the same parity. Construction: waste
// (T-d)/2 back-and-forth "DU" pairs at column 1 (always free, never the
// target as N >= 3), then a shortest path that is monotone in column
// with the fewest row switches (DP over maximal column segments of
// constant blocked pattern). Commands are compressed with the doubling
// grammar: rep(unit, k) by binary recursion costs O(log k) characters.
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

// command expanding to `unit` repeated k times
string rep(const string& unit, int64 k) {
	if (k <= 0) return "";
	if (k == 1) return unit;
	string half = rep(unit, k / 2);
	string s = "(" + half + ")r";
	if (k % 2) s += unit;
	return s;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int64 N, T;
	int G;
	if (!(cin >> N >> T >> G)) return 0;
	int K;
	cin >> K;
	vector<pair<int64, int64>> bush[3];
	for (int i = 0; i < K; i++) {
		int R; int64 A, B;
		cin >> R >> A >> B;
		bush[R].push_back({A, B});
	}
	auto blockedAt = [&](int row, int64 col) -> bool {
		for (auto& iv : bush[row]) if (col >= iv.first && col <= iv.second) return true;
		return false;
	};
	// Maximal segments of columns with a constant blocked pattern.
	vector<int64> pts = {1, N + 1};
	for (int r = 1; r <= 2; r++) for (auto& iv : bush[r]) {
		pts.push_back(iv.first);
		if (iv.second + 1 <= N) pts.push_back(iv.second + 1);
	}
	sort(pts.begin(), pts.end());
	pts.erase(unique(pts.begin(), pts.end()), pts.end());
	struct Seg { int64 from, to; bool b1, b2; }; // columns [from, to)
	vector<Seg> segs;
	for (size_t i = 0; i + 1 < pts.size(); i++) {
		int64 f = pts[i], t = min(pts[i + 1], N + 1);
		if (f > N) break;
		segs.push_back({f, t, blockedAt(1, f), blockedAt(2, f)});
	}
	for (auto& sg : segs) if (sg.b1 && sg.b2) { cout << "Impossible\n"; return 0; }
	// DP: state (i, row) = standing on cell (row, segs[i].from) [for
	// i = S: cell (row, N)], cost = vertical moves used so far.
	int S = (int)segs.size();
	const int64 INF = (int64)4e18;
	vector<array<int64, 3>> dp(S + 1, {INF, INF, INF});
	vector<array<int, 3>> choice(S + 1, {-1, -1, -1});
	dp[0][1] = 0;
	for (int i = 0; i < S; i++) {
		auto& sg = segs[i];
		for (int row = 1; row <= 2; row++) {
			if (dp[i][row] == INF) continue;
			if ((row == 1 && sg.b1) || (row == 2 && sg.b2)) continue; // entering cell blocked (should not occur)
			if (dp[i][row] < dp[i + 1][row]) { dp[i + 1][row] = dp[i][row]; choice[i + 1][row] = row; }
			if (!sg.b1 && !sg.b2) {
				int other = 3 - row;
				if (dp[i][row] + 1 < dp[i + 1][other]) { dp[i + 1][other] = dp[i][row] + 1; choice[i + 1][other] = row; }
			}
		}
	}
	if (dp[S][G] == INF) { cout << "Impossible\n"; return 0; }
	int64 d = (N - 1) + dp[S][G];
	if (T < d || ((T - d) & 1LL)) { cout << "Impossible\n"; return 0; }
	// stateRow[i] = row when standing at the first column of segment i.
	vector<int> stateRow(S + 1);
	stateRow[S] = G;
	for (int i = S; i >= 1; i--) stateRow[i - 1] = choice[i][stateRow[i]];
	// Emit moves. Segment 0 starts at (1,1). For i >= 1 the first R of
	// the segment is the entry move (in the row carried over); a switch
	// recorded for this segment is emitted right after arriving at its
	// first column (both cells are free throughout a switch segment).
	vector<pair<char, int64>> parts; // ('R', k) or ('U'/'D', 1)
	int curRow = 1;
	for (int i = 0; i < S; i++) {
		int64 len = segs[i].to - segs[i].from;
		int64 rMoves = len - (i == 0 ? 1 : 0); // total R moves charged to this segment
		int64 entry = (i == 0 ? 0 : 1);
		if (entry && rMoves > 0) { parts.push_back({'R', 1}); rMoves--; }
		if (stateRow[i + 1] != curRow) {
			parts.push_back({stateRow[i + 1] == 2 ? 'D' : 'U', 1});
			curRow = stateRow[i + 1];
		}
		if (rMoves > 0) parts.push_back({'R', rMoves});
	}
	int64 waste = (T - d) / 2;
	string cmd = rep("DU", waste);
	for (auto& p : parts) {
		if (p.first == 'R') cmd += rep("R", p.second);
		else cmd += p.first;
	}
	cout << cmd << "\n";
	return 0;
}
