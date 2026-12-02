// NP2112 - Bracket Sequence (bracket)
// Count completions of the pattern into a valid super
// bracket sequence. S denotes a star-run of length
// 1..k. The grammar from the statement:
//   base: (), (S)
//   A, B valid -> AB, ASB valid
//   A valid -> (A), (SA), (AS) valid
// Counting strings (not parses) needs the canonical
// decomposition, which is unique because the bracket
// skeleton is a correct bracket sequence and star-runs
// between blocks are maximal:
//   V    = Block Rest
//   Rest = empty | V | S V      (disjoint by first char)
//   Block = '(' C ')'
//   C    = empty | S | V | S V | V S
//          (disjoint: a valid string ends with ')',
//           so V S is told apart from V by the last
//           char, and S from S V likewise)
// Interval DP over half-open intervals [l, r):
//   Star[l][r]: [l, r) can be all stars (1 way)
//   H[l][r]  = sum_m Star[l][m] * V[m][r]
//   H2[l][r] = sum_m V[l][m] * Star[m][r]
//   Block[l][r] = open/close match ? C[l+1][r-1] : 0
//   V[l][r]  = sum_m Block[l][m] * Rest[m][r]
//   Rest[l][r] = (l == r) + V[l][r] + H[l][r]
//   C[l][r]  = Star[l][r] + V[l][r] + H[l][r] + H2[l][r]
// O(n^3) for n <= 500.
#include <bits/stdc++.h>
using namespace std;
const int MOD = 1000000007;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!freopen("bracket.in", "r", stdin)) return 0;
	freopen("bracket.out", "w", stdout);
	int n, k;
	if (!(cin >> n >> k)) return 0;
	string s;
	cin >> s;
	vector<int> badStar(n + 1, 0);
	for (int i = 0; i < n; i++) badStar[i + 1] = badStar[i] + (s[i] != '*' && s[i] != '?');
	auto Star = [&](int l, int r) -> int {
		if (r - l < 1 || r - l > k) return 0;
		return badStar[r] - badStar[l] == 0 ? 1 : 0;
	};
	vector<vector<int>> V(n + 1, vector<int>(n + 1, 0));
	vector<vector<int>> C(n + 1, vector<int>(n + 1, 0));
	vector<vector<int>> H(n + 1, vector<int>(n + 1, 0));
	vector<vector<int>> H2(n + 1, vector<int>(n + 1, 0));
	vector<vector<int>> Rest(n + 1, vector<int>(n + 1, 0));
	for (int i = 0; i <= n; i++) { C[i][i] = 1; Rest[i][i] = 1; }
	auto canOpen = [&](int i) { return s[i] == '(' || s[i] == '?'; };
	auto canClose = [&](int i) { return s[i] == ')' || s[i] == '?'; };
	for (int len = 1; len <= n; len++) {
		for (int l = 0; l + len <= n; l++) {
			int r = l + len;
			long long h = 0, h2 = 0;
			for (int m = l + 1; m <= r; m++) if (Star(l, m)) h += V[m][r];
			for (int m = l; m < r; m++) if (Star(m, r)) h2 += V[l][m];
			H[l][r] = int(h % MOD);
			H2[l][r] = int(h2 % MOD);
			long long v = 0;
			if (canOpen(l)) {
				for (int m = l + 2; m <= r; m++) {
					if (!canClose(m - 1)) continue;
					int block = C[l + 1][m - 1];
					if (block) v += (long long)block * Rest[m][r];
				}
			}
			V[l][r] = int(v % MOD);
			C[l][r] = (int)(((long long)Star(l, r) + V[l][r] + H[l][r] + H2[l][r]) % MOD);
			Rest[l][r] = (int)(((long long)V[l][r] + H[l][r]) % MOD);
		}
	}
	cout << V[0][n] % MOD << "\n";
	return 0;
}
