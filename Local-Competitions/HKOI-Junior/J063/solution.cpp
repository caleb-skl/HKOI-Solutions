// J063 Sudoku: solve the 9x9 puzzle (the statement promises
// only the centre region is empty, but a general backtracking
// solver with most-constrained-cell choice handles any input,
// including inconsistent givens -> "No solution").
#include <bits/stdc++.h>
using namespace std;

int g[9][9];
int rowM[9], colM[9], boxM[9];

bool dfs() {
	// pick the empty cell with fewest candidates
	int bi = -1, bj = -1, bmask = 0, bcnt = 10;
	for (int i = 0; i < 9; i++) {
		for (int j = 0; j < 9; j++) {
			if (g[i][j] != 0) continue;
			int mask = ~(rowM[i] | colM[j] | boxM[(i / 3) * 3 + j / 3]) & 0x1FF;
			int cnt = __builtin_popcount((unsigned)mask);
			if (cnt == 0) return false;
			if (cnt < bcnt) { bcnt = cnt; bi = i; bj = j; bmask = mask; }
		}
	}
	if (bi == -1) return true;
	int b = (bi / 3) * 3 + bj / 3;
	for (int d = 0; d < 9; d++) {
		if (!(bmask & (1 << d))) continue;
		g[bi][bj] = d + 1;
		rowM[bi] |= 1 << d; colM[bj] |= 1 << d; boxM[b] |= 1 << d;
		if (dfs()) return true;
		g[bi][bj] = 0;
		rowM[bi] &= ~(1 << d); colM[bj] &= ~(1 << d); boxM[b] &= ~(1 << d);
	}
	return false;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	for (int i = 0; i < 9; i++)
		for (int j = 0; j < 9; j++) {
			if (!(cin >> g[i][j])) return 0;
		}
	bool ok = true;
	for (int i = 0; i < 9 && ok; i++) {
		for (int j = 0; j < 9; j++) {
			int v = g[i][j];
			if (v == 0) continue;
			if (v < 1 || v > 9) { ok = false; break; }
			int bit = 1 << (v - 1);
			int b = (i / 3) * 3 + j / 3;
			if ((rowM[i] & bit) || (colM[j] & bit) || (boxM[b] & bit)) { ok = false; break; }
			rowM[i] |= bit; colM[j] |= bit; boxM[b] |= bit;
		}
	}
	if (ok) ok = dfs();
	if (!ok) {
		cout << "No solution\n";
		return 0;
	}
	for (int i = 0; i < 9; i++) {
		for (int j = 0; j < 9; j++) {
			if (j) cout << ' ';
			cout << g[i][j];
		}
		cout << "\n";
	}
	return 0;
}
