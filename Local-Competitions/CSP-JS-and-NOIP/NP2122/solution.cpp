// NP2122 - Sequence (sequence)
// Sum of weights of sequences a_1..a_n in [0, m] with
// popcount(S) <= k, where S = sum 2^{a_i} and the weight
// of a sequence is prod v_{a_i}. Process the bits of S
// from low to high: at bit j choose c_j = #{i : a_i = j}
// (c_j = 0 for j > m); with the incoming carry, the bit
// of S is (c_j + carry) mod 2 and the next carry is
// (c_j + carry) / 2. Choosing which of the remaining
// positions take value j contributes a binomial factor,
// so the DP over (used, carry, ones) with transitions
// weighted by C(rem, c) * v_j^c accumulates exactly the
// multinomial-weighted sum. Mod 998244353.
#include <bits/stdc++.h>
using namespace std;
const int MOD = 998244353;
int addmod(int a, int b) { int s = a + b; return s >= MOD ? s - MOD : s; }

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!freopen("sequence.in", "r", stdin)) return 0;
	freopen("sequence.out", "w", stdout);
	int n, m, k;
	if (!(cin >> n >> m >> k)) return 0;
	vector<int> v(m + 1);
	for (int i = 0; i <= m; i++) cin >> v[i];
	// binomials
	vector<vector<int>> C(n + 1, vector<int>(n + 1, 0));
	for (int i = 0; i <= n; i++) {
		C[i][0] = C[i][i] = 1;
		for (int j = 1; j < i; j++) C[i][j] = addmod(C[i - 1][j - 1], C[i - 1][j]);
	}
	// powers v_j^c
	vector<vector<int>> pw(m + 1, vector<int>(n + 1, 1));
	for (int j = 0; j <= m; j++)
		for (int c = 1; c <= n; c++) pw[j][c] = (long long)pw[j][c - 1] * v[j] % MOD;
	static int dp[35][35][35], ndp[35][35][35];
	dp[0][0][0] = 1;
	int maxBit = m + 10;
	for (int bit = 0; bit <= maxBit; bit++) {
		memset(ndp, 0, sizeof(ndp));
		for (int used = 0; used <= n; used++) {
			for (int carry = 0; carry <= n; carry++) {
				for (int ones = 0; ones <= k; ones++) {
					int val = dp[used][carry][ones];
					if (!val) continue;
					int cmax = (bit <= m) ? (n - used) : 0;
					for (int c = 0; c <= cmax; c++) {
						int tot = c + carry;
						int nones = ones + (tot & 1);
						if (nones > k) continue;
						int ncarry = tot >> 1;
						long long add = val;
						add = add * C[n - used][c] % MOD;
						if (bit <= m) add = add * pw[bit][c] % MOD;
						ndp[used + c][ncarry][nones] = (ndp[used + c][ncarry][nones] + add) % MOD;
					}
				}
			}
		}
		memcpy(dp, ndp, sizeof(dp));
	}
	long long ans = 0;
	for (int ones = 0; ones <= k; ones++) ans += dp[n][0][ones];
	cout << ans % MOD << "\n";
	return 0;
}
