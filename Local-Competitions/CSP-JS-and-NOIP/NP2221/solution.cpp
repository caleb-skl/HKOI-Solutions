// NP2221 - Planting Flowers (plant)
// Count C-shaped and F-shaped plantings in an n x m grid
// with pits. For a fixed spine column y0 and row x let
// A[x][y0] = number of choices for an arm's right end in
// row x starting at y0 (the non-pit cells strictly to the
// right of y0 up to the first pit). Inside one vertical
// non-pit segment of column y0, rows l..r:
//   C-shapes: sum over x2 of A[x2] * (sum of A[x1] for
//             l <= x1 <= x2 - 2)          (gap at least 2)
//   F-shapes: sum over x2 of A[x2] * (sum of A[x1] for
//             l <= x1 <= x2 - 2) * (r - x2)
//             (x3 can be any of the r - x2 rows below x2)
// Both are one pass per segment with a lag-2 prefix sum,
// so the whole grid is O(n m) per test case.
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 998244353;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!freopen("plant.in", "r", stdin)) return 0;
	freopen("plant.out", "w", stdout);
	int T, id;
	if (!(cin >> T >> id)) return 0;
	while (T--) {
		int n, m, c, f;
		cin >> n >> m >> c >> f;
		vector<string> g(n);
		for (int i = 0; i < n; i++) cin >> g[i];
		// A[i][j]: arm choices to the right of (i, j)
		vector<vector<int>> A(n, vector<int>(m, 0));
		for (int i = 0; i < n; i++) {
			int nextPit = m;
			for (int j = m - 1; j >= 0; j--) {
				if (g[i][j] == '1') nextPit = j;
				else A[i][j] = nextPit - 1 - j;
			}
		}
		long long VC = 0, VF = 0;
		vector<int> colA(n);
		for (int j = 0; j < m; j++) {
			int i = 0;
			while (i < n) {
				if (g[i][j] == '1') { i++; continue; }
				int l = i;
				while (i < n && g[i][j] == '0') { colA[i] = A[i][j]; i++; }
				int r = i - 1;
				long long pref = 0; // sum of A[x1], x1 <= current - 2
				for (int x = l; x <= r; x++) {
					if (x - 2 >= l) {
						pref += colA[x - 2];
						if (pref >= MOD) pref -= MOD;
					}
					if (pref == 0 || colA[x] == 0) continue;
					long long ways = pref * colA[x] % MOD;
					VC += ways;
					if (VC >= MOD) VC -= MOD;
					VF = (VF + ways * (r - x)) % MOD;
				}
			}
		}
		cout << (c ? VC : 0) << ' ' << (f ? VF : 0) << '\n';
	}
	return 0;
}
