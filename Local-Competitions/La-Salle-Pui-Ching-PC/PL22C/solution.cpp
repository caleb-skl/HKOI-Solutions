// PL22C - Carpark
// Construction: make every column c with c % 5 == 4 a road
// column (all zeros). The remaining columns form strips of
// width 4, plus a final strip of width (M - 1 - last road)
// in {0,1,2,3,4}. Inside a strip, tile column pairs
// horizontally in every row; if the strip width is odd, its
// last column is tiled vertically. Every horizontal domino
// then has a cell next to a road column or on the boundary,
// and every vertical domino lies in a boundary column, so
// all spots are accessible. Roads take floor(M/5) columns,
// i.e. at most 1/5 of the cells; a vertical strip column
// with odd N leaves one extra zero, which the case analysis
// in the README shows still keeps coverage >= 80% (choose
// the transposed construction when N is odd and it is
// better: if N is odd and M even, transpose; if both are
// odd, pick the orientation with fewer zeros).
#include <bits/stdc++.h>
using namespace std;

// column-roads construction for an n x m grid
vector<vector<int>> build(int n, int m) {
	vector<vector<int>> g(n, vector<int>(m, 0));
	int label = 0;
	vector<int> isRoad(m, 0);
	for (int c = 0; c < m; c++) if (c % 5 == 4) isRoad[c] = 1;
	int c = 0;
	while (c < m) {
		if (isRoad[c]) { c++; continue; }
		int c0 = c;
		while (c < m && !isRoad[c]) c++;
		int c1 = c - 1; // strip [c0, c1]
		int w = c1 - c0 + 1;
		int pairEnd = (w % 2 == 0) ? c1 : c1 - 1;
		for (int cc = c0; cc + 1 <= pairEnd; cc += 2) {
			for (int r = 0; r < n; r++) {
				++label;
				g[r][cc] = g[r][cc + 1] = label;
			}
		}
		if (w % 2 == 1) {
			int cc = c1;
			for (int r = 0; r + 1 < n; r += 2) {
				++label;
				g[r][cc] = g[r + 1][cc] = label;
			}
			// if n is odd the last cell stays 0 (a road cell)
		}
	}
	return g;
}

vector<vector<int>> transpose(const vector<vector<int>>& g) {
	int n = g.size(), m = g[0].size();
	vector<vector<int>> t(m, vector<int>(n));
	for (int i = 0; i < n; i++)
		for (int j = 0; j < m; j++) t[j][i] = g[i][j];
	return t;
}

int countZeros(const vector<vector<int>>& g) {
	int z = 0;
	for (auto& row : g) for (int v : row) if (v == 0) z++;
	return z;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	vector<vector<int>> g;
	if (N % 2 == 0) {
		g = build(N, M);
	} else if (M % 2 == 0) {
		g = transpose(build(M, N));
	} else {
		auto a = build(N, M);
		auto b = transpose(build(M, N));
		g = (countZeros(a) <= countZeros(b)) ? a : b;
	}
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < M; j++) {
			if (j) cout << ' ';
			cout << g[i][j];
		}
		cout << '\n';
	}
	return 0;
}
