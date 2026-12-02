// PL16I RNG
// Only the values g(x) = (a x^3 + b x^2 + c x + d) mod m
// for x in {1, 2, 3, 4} matter: the sequence is the orbit
// of X_1 under g. Enumerate all 4^4 functions g and all
// X_1 (1024 candidates), simulate 15 terms, keep the
// first g consistent with the pattern. Realising g:
// solve the Vandermonde system P(x) = g(x) over F_5
// (nodes 1..4, determinant 12, coprime to 5, so a unique
// solution exists) with m = 5; the coefficients land in
// [0, 4], inside the allowed [0, 1023], and every g(x)
// in [1, 4] is a valid residue mod 5. If no (g, X_1) is
// consistent, the answer is six -1s.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string s;
	if (!(cin >> s)) return 0;
	int want[15];
	for (int i = 0; i < 15; i++) want[i] = (s[i] == '?' ? 0 : s[i] - '0');
	// enumerate g: g[1..4], each in 1..4 (base-4 counter)
	for (int mask = 0; mask < 256; mask++) {
		int g[5];
		int t = mask;
		for (int x = 1; x <= 4; x++) { g[x] = t % 4 + 1; t /= 4; }
		for (int x1 = 1; x1 <= 4; x1++) {
			int cur = x1;
			bool ok = true;
			for (int i = 0; i < 15; i++) {
				if (want[i] != 0 && want[i] != cur) { ok = false; break; }
				cur = g[cur];
			}
			if (!ok) continue;
			// Solve sum_{p} coef[p] * x^p = g(x) (mod 5), x = 1..4,
			// unknowns ordered (a, b, c, d) for powers (3, 2, 1, 0).
			// Gaussian elimination over F_5.
			auto mod5 = [](int v) { return ((v % 5) + 5) % 5; };
			int A[4][5];
			for (int x = 1; x <= 4; x++) {
				int pw[4] = {x * x * x % 5, x * x % 5, x % 5, 1};
				for (int j = 0; j < 4; j++) A[x - 1][j] = pw[j];
				A[x - 1][4] = g[x] % 5;
			}
			for (int col = 0, row = 0; col < 4; col++, row++) {
				int piv = -1;
				for (int i = row; i < 4; i++) if (A[i][col] != 0) { piv = i; break; }
				swap(A[piv], A[row]);
				int inv = 1;
				for (int cand = 1; cand < 5; cand++) if (A[row][col] * cand % 5 == 1) inv = cand;
				for (int j = col; j < 5; j++) A[row][j] = mod5(A[row][j] * inv);
				for (int i = 0; i < 4; i++) {
					if (i == row || A[i][col] == 0) continue;
					int f = A[i][col];
					for (int j = col; j < 5; j++) A[i][j] = mod5(A[i][j] - f * A[row][j]);
				}
			}
			int coef[4];
			for (int i = 0; i < 4; i++) coef[i] = mod5(A[i][4]);
			cout << coef[0] << ' ' << coef[1] << ' ' << coef[2] << ' ' << coef[3]
			     << " 5 " << x1 << "\n";
			return 0;
		}
	}
	cout << "-1 -1 -1 -1 -1 -1\n";
	return 0;
}
