// T103 Tiles
// An operation choosing M slides the bottom-right M x M square one cell
// down-right; equivalently, with B = N - M, it shifts exactly the tiles
// currently on cells with min(i, j) >= B. Induction on the operations
// shows that tiles starting at the same depth min(i, j) are shifted by
// exactly the same operations, so every tile starting at depth a has
// one common shift s_a, and s_a is non-decreasing in a.
// Given the shifts, a tile at (i, j) survives iff s_a <= N-1-max(i, j),
// landing at (i + s_a, j + s_a) - feasible only if the target colour
// there equals its own colour; otherwise it is discarded and scores
// +1 (white) or -1 (black). DP over depths with prefix maxima over
// s' <= s, using per-depth discard prefix sums (tiles sorted by their
// survival limit) and a mismatch table bad[a][s] built from all
// same-diagonal (start, landing) pairs whose colours differ.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<string> S(N), T(N);
	for (int i = 0; i < N; i++) cin >> S[i];
	for (int i = 0; i < N; i++) cin >> T[i];
	// tiles grouped by depth a = min(i, j); each tile: lim = N-1-max(i,j), dv = discard value
	vector<vector<pair<int,int>>> byDepth(N); // (lim, dv)
	vector<vector<int>> bad(N, vector<int>(N + 1, 0));
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			int a = min(i, j);
			int lim = N - 1 - max(i, j);
			int dv = (S[i][j] == '0') ? 1 : -1;
			byDepth[a].push_back({lim, dv});
			// mismatch pairs along this diagonal starting at (i, j):
			// landing (i+s, j+s) for s = 1..lim with T != S makes shift s infeasible for depth a
			for (int s = 1; s <= lim; s++) {
				if (T[i + s][j + s] != S[i][j]) bad[a][s]++;
			}
			if (lim >= 0 && T[i][j] != S[i][j]) bad[a][0]++;
		}
	}
	// val[a][s] = total dv of tiles at depth a with lim < s (discarded), for s = 0..N
	vector<vector<int>> val(N, vector<int>(N + 1, 0));
	for (int a = 0; a < N; a++) {
		auto &v = byDepth[a];
		sort(v.begin(), v.end());
		vector<int> pref(v.size() + 1, 0);
		for (size_t k = 0; k < v.size(); k++) pref[k + 1] = pref[k] + v[k].second;
		for (int s = 0; s <= N; s++) {
			int cnt = lower_bound(v.begin(), v.end(), make_pair(s, -1000000),
				[](const pair<int,int>& x, const pair<int,int>& y){ return x.first < y.first; }) - v.begin();
			val[a][s] = pref[cnt];
		}
	}
	const int NEG = -1e9;
	vector<int> dpPrev(N + 1, NEG), dpCur(N + 1, NEG);
	for (int a = 0; a < N; a++) {
		int best = NEG;
		for (int s = 0; s <= N; s++) {
			if (a == 0) best = 0;
			else best = max(best, dpPrev[s]);
			dpCur[s] = (bad[a][s] == 0 && best > NEG / 2) ? best + val[a][s] : NEG;
		}
		dpPrev.swap(dpCur);
	}
	int ans = NEG;
	for (int s = 0; s <= N; s++) ans = max(ans, dpPrev[s]);
	cout << ans << "\n";
	return 0;
}
