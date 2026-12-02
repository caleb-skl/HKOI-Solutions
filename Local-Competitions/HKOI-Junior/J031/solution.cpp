// J031 Be Jewelled: try every swap right or down. After a
// swap, the scoring jewels are all cells belonging to a
// horizontal or vertical run of >= 3 equal letters (counted
// once); with n scoring jewels the score is 5 * 3^(n-3). The
// input guarantees no runs before the swap, so every run
// passes through a swapped cell and n <= 25 -- the score fits
// easily in 64-bit. Output the maximum score and all moves
// achieving it, in row, column, d-before-r order; "No move"
// if no swap scores.
#include <bits/stdc++.h>
using namespace std;

int countScoring(const vector<string>& g) {
	bool mark[9][9] = {};
	for (int i = 0; i < 9; i++) {
		for (int j = 0; j < 9;) {
			int j2 = j;
			while (j2 + 1 < 9 && g[i][j2 + 1] == g[i][j]) j2++;
			if (j2 - j + 1 >= 3)
				for (int k = j; k <= j2; k++) mark[i][k] = true;
			j = j2 + 1;
		}
	}
	for (int j = 0; j < 9; j++) {
		for (int i = 0; i < 9;) {
			int i2 = i;
			while (i2 + 1 < 9 && g[i2 + 1][j] == g[i][j]) i2++;
			if (i2 - i + 1 >= 3)
				for (int k = i; k <= i2; k++) mark[k][j] = true;
			i = i2 + 1;
		}
	}
	int n = 0;
	for (int i = 0; i < 9; i++)
		for (int j = 0; j < 9; j++)
			if (mark[i][j]) n++;
	return n;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	vector<string> g(9);
	for (int i = 0; i < 9; i++) if (!(cin >> g[i])) return 0;
	long long best = -1;
	vector<string> moves;
	for (int r = 0; r < 9; r++) {
		for (int c = 0; c < 9; c++) {
			// d before r at the same cell
			const int dr[2] = {1, 0};
			const int dc[2] = {0, 1};
			const char dn[2] = {'d', 'r'};
			for (int d = 0; d < 2; d++) {
				int nr = r + dr[d], nc = c + dc[d];
				if (nr >= 9 || nc >= 9) continue;
				if (g[r][c] == g[nr][nc]) continue;
				vector<string> h = g;
				swap(h[r][c], h[nr][nc]);
				int n = countScoring(h);
				if (n < 3) continue;
				long long score = 5;
				for (int e = 0; e < n - 3; e++) score *= 3;
				string mv = "(" + to_string(r + 1) + ", " + to_string(c + 1) + ") " + dn[d];
				if (score > best) {
					best = score;
					moves = {mv};
				} else if (score == best) {
					moves.push_back(mv);
				}
			}
		}
	}
	if (best < 0) {
		cout << "No move\n";
		return 0;
	}
	cout << best << "\n";
	for (auto& m : moves) cout << m << "\n";
	return 0;
}
