// PL18L Labyrinth
// Feasibility (verified exhaustively for W <= 8 against
// all obstacle subsets): possible iff a == b, or
// a = b (mod 2) with min(a, b) >= 2 and a + b >= 8.
// Parity is forced by the chessboard colouring; a = 1
// or b = 1 forces that side's distance to 1. Otherwise,
// delay the nearer start: if a < b, block (1, 1) and
// every middle-row cell except (2, g) with
// g = (a + b - 2) / 2 >= 3. A must cross to the bottom
// row at column g and enter X through (3, 1), taking
// (g - a) + 2 + (g - 1) + 1 = b steps, while B walks
// the bottom row in exactly b steps. Symmetric if b < a.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int W, a, b;
	if (!(cin >> W >> a >> b)) return 0;
	bool possible;
	if (a == b) possible = true;
	else if ((a % 2) != (b % 2)) possible = false;
	else if (min(a, b) < 2) possible = false;
	else if (a + b < 8) possible = false;
	else possible = true;
	if (!possible) { cout << "Impossible\n"; return 0; }
	vector<string> grid(3, string(W, '.'));
	grid[0][a - 1] = 'A';
	grid[2][b - 1] = 'B';
	grid[1][0] = 'X';
	if (a < b) {
		int g = (a + b - 2) / 2; // 1-indexed column of the gap, >= 3
		grid[0][0] = '*';
		for (int c = 2; c <= W; c++) if (c != g) grid[1][c - 1] = '*';
	} else if (b < a) {
		int g = (a + b - 2) / 2;
		grid[2][0] = '*';
		for (int c = 2; c <= W; c++) if (c != g) grid[1][c - 1] = '*';
	}
	cout << "Possible\n";
	for (auto& row : grid) cout << row << "\n";
	return 0;
}
