// PL21G - Gold Medal Bout
// Construct game scores for a best-of-7 match (first
// to 4 games) with given point totals P1, P2 and
// winner W, or report -1. A game won by a player ends
// (11, t) with t <= 9, or (t + 2, t) with t >= 10.
// The loser of the match wins g in {0, 1, 2, 3} games;
// putting the loser's games first makes the winner's
// 4th win the last game automatically. Relative to the
// base scores (11, 0) for a winner's game and (0, 11)
// for a loser's game, the winner must gain Rw = Pw - 44
// extra points and the loser Rl = Pl - 11g, where each
// game contributes:
//   winner's game: (0, t), 0 <= t <= 9   [regular]
//               or (s, s + 9), s >= 1    [deuce]
//   loser's game:  (t, 0), 0 <= t <= 9   [regular]
//               or (s + 9, s), s >= 1    [deuce]
// A DP over the games tracks reachable (rw, rl) pairs
// (regular moves are row/column windows of size 10,
// deuce moves are diagonal prefix queries), then the
// choices are reconstructed backwards.
#include <bits/stdc++.h>
using namespace std;

struct Choice { int type; int val; }; // type 0 regular (val = t), 1 deuce (val = s)

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int P1, P2, W;
	if (!(cin >> P1 >> P2 >> W)) return 0;
	int Pw = (W == 1 ? P1 : P2);
	int Pl = (W == 1 ? P2 : P1);
	for (int g = 0; g <= 3; g++) {
		int Rw = Pw - 44;
		int Rl = Pl - 11 * g;
		if (Rw < 0 || Rl < 0) continue;
		// game sequence: g loser games, then 4 winner games (points DP
		// order); output order will be loser games first anyway.
		vector<int> gameIsW; // per DP step: 1 = winner's game
		for (int i = 0; i < g; i++) gameIsW.push_back(0);
		for (int i = 0; i < 4; i++) gameIsW.push_back(1);
		int G = (int)gameIsW.size();
		vector<vector<vector<char>>> reach(G + 1, vector<vector<char>>(Rw + 1, vector<char>(Rl + 1, 0)));
		reach[0][0][0] = 1;
		for (int step = 0; step < G; step++) {
			auto& cur = reach[step];
			auto& nxt = reach[step + 1];
			// row prefix (over rl) and column prefix (over rw)
			vector<vector<int>> rowPref(Rw + 1, vector<int>(Rl + 2, 0));
			for (int i = 0; i <= Rw; i++)
				for (int j = 0; j <= Rl; j++)
					rowPref[i][j + 1] = rowPref[i][j] + cur[i][j];
			vector<vector<int>> colPref(Rw + 2, vector<int>(Rl + 1, 0));
			for (int i = 0; i <= Rw; i++)
				for (int j = 0; j <= Rl; j++)
					colPref[i + 1][j] = colPref[i][j] + cur[i][j];
			// diagonal prefix: diag d = rl - rw (shifted by Doff)
			int Doff = Rw + 10;
			vector<vector<int>> diagPref(2 * Rw + Rl + 21);
			for (int d = 0; d < (int)diagPref.size(); d++) {
				int dd = d - Doff; // rl - rw
				diagPref[d].assign(Rw + 2, 0);
				for (int i = 0; i <= Rw; i++) {
					int j = i + dd;
					int val = (j >= 0 && j <= Rl) ? cur[i][j] : 0;
					diagPref[d][i + 1] = diagPref[d][i] + val;
				}
			}
			auto diagSumLE = [&](int dd, int iMax) -> int {
				if (iMax < 0) return 0;
				int di = dd + Doff;
				if (di < 0 || di >= (int)diagPref.size()) return 0;
				if (iMax > Rw) iMax = Rw;
				return diagPref[di][iMax + 1];
			};
			for (int i = 0; i <= Rw; i++) {
				for (int j = 0; j <= Rl; j++) {
					bool ok = false;
					if (gameIsW[step]) {
						// regular: (0, t): same rw, rl - t in [j - 9, j] of cur at (i, .)
						int lo = max(0, j - 9);
						if (rowPref[i][j + 1] - rowPref[i][lo] > 0) ok = true;
						// deuce: (s, s + 9): prev (i - s, j - s - 9), diagonal (j - 9) - i = j - i - 9, rows <= i - 1
						if (!ok && diagSumLE(j - i - 9, i - 1) > 0) ok = true;
					} else {
						// regular: (t, 0): rw - t in [i - 9, i] at column j
						int lo = max(0, i - 9);
						if (colPref[i + 1][j] - colPref[lo][j] > 0) ok = true;
						// deuce: (s + 9, s): prev (i - s - 9, j - s), diagonal (j - s) - (i - s - 9) = j - i + 9, rows <= i - 10
						if (!ok && diagSumLE(j - i + 9, i - 10) > 0) ok = true;
					}
					nxt[i][j] = ok;
				}
			}
		}
		if (!reach[G][Rw][Rl]) continue;
		// reconstruct
		vector<Choice> choices(G);
		int ci = Rw, cj = Rl;
		for (int step = G - 1; step >= 0; step--) {
			auto& cur = reach[step];
			bool found = false;
			if (gameIsW[step]) {
				for (int t = 0; t <= 9 && cj - t >= 0 && !found; t++) {
					if (cur[ci][cj - t]) { choices[step] = {0, t}; cj -= t; found = true; }
				}
				for (int s = 1; !found && ci - s >= 0 && cj - s - 9 >= 0; s++) {
					if (cur[ci - s][cj - s - 9]) { choices[step] = {1, s}; ci -= s; cj -= s + 9; found = true; }
				}
			} else {
				for (int t = 0; t <= 9 && ci - t >= 0 && !found; t++) {
					if (cur[ci - t][cj]) { choices[step] = {0, t}; ci -= t; found = true; }
				}
				for (int s = 1; !found && ci - s - 9 >= 0 && cj - s >= 0; s++) {
					if (cur[ci - s - 9][cj - s]) { choices[step] = {1, s}; ci -= s + 9; cj -= s; found = true; }
				}
			}
			if (!found) break; // should not happen
		}
		// build game scores in (winner points, loser points)
		vector<pair<int,int>> games; // in output order: loser games first (DP order already loser-first)
		for (int step = 0; step < G; step++) {
			auto ch = choices[step];
			if (gameIsW[step]) {
				if (ch.type == 0) games.push_back({11, ch.val});
				else games.push_back({11 + ch.val, ch.val + 9});
			} else {
				if (ch.type == 0) games.push_back({ch.val, 11});
				else games.push_back({ch.val + 9, ch.val + 11});
			}
		}
		// output
		if (W == 1) cout << 4 << ' ' << g << "\n";
		else cout << g << ' ' << 4 << "\n";
		for (auto& gm : games) {
			int wp = gm.first, lp = gm.second;
			if (W == 1) cout << wp << ' ' << lp << "\n";
			else cout << lp << ' ' << wp << "\n";
		}
		return 0;
	}
	cout << -1 << "\n";
	return 0;
}
