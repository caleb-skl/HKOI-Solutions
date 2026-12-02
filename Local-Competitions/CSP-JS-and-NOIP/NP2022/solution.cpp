// NP2022 - String Matching
// Count triples (a, b, i), a, b, i >= 1, such that
// S = (AB)^i C with |A| = a, |B| = b, C nonempty, and
// F(A) <= F(C), where F counts letters with odd frequency.
// With L = a + b, the string condition is that the prefix
// of length i*L is L-periodic, i.e. i*L <= L + Z[L] (Z =
// Z-function), plus i*L <= n - 1 so C is nonempty.
// For fixed L and i, C is the suffix starting at i*L, and
// the valid a in [1, L-1] are counted by popcount classes
// of the prefix parity masks.
#include <bits/stdc++.h>
using namespace std;

static long long solveOne(const string& s) {
	int n = (int)s.size();
	if (n < 3) return 0;
	// Z-function
	vector<int> z(n, 0);
	z[0] = n;
	for (int i = 1, l = 0, r = 0; i < n; i++) {
		if (i <= r) z[i] = min(r - i + 1, z[i - l]);
		while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
		if (i + z[i] - 1 > r) { l = i; r = i + z[i] - 1; }
	}
	// parity masks of prefixes; FA[j] = F(S[0..j))
	vector<int> FA(n + 1, 0);
	uint32_t mask = 0;
	for (int j = 0; j < n; j++) {
		mask ^= 1u << (s[j] - 'a');
		FA[j + 1] = __builtin_popcount(mask);
	}
	// F of suffix starting at position p: popcount(prefMask[n] ^ prefMask[p])
	vector<int> FS(n + 1, 0);
	uint32_t total = mask;
	// recompute prefix masks array for suffix queries
	vector<uint32_t> pm(n + 1, 0);
	for (int j = 0; j < n; j++) pm[j + 1] = pm[j] ^ (1u << (s[j] - 'a'));
	for (int p = 0; p <= n; p++) FS[p] = __builtin_popcount(total ^ pm[p]);
	// cntLE[k][j] = #{0 <= a <= j : FA[a] <= k}
	vector<vector<int>> cntLE(27, vector<int>(n + 1, 0));
	for (int j = 0; j <= n; j++) {
		for (int k = 0; k <= 26; k++)
			cntLE[k][j] = (j ? cntLE[k][j - 1] : 0) + (FA[j] <= k ? 1 : 0);
	}
	long long ans = 0;
	for (int L = 2; L <= n - 1; L++) {
		long long lim = (long long)L + z[L];
		if (lim > n - 1) lim = n - 1;
		int iMax = (int)(lim / L);
		for (int i = 1; i <= iMax; i++) {
			int K = FS[i * L]; // F(C), C = suffix from i*L
			// a in [1, L-1] with FA[a] <= K; a = 0 always counted, subtract it
			ans += cntLE[K][L - 1] - 1;
		}
	}
	return ans;
}

int main() {
	if (!freopen("string.in", "r", stdin)) return 0;
	if (!freopen("string.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int T;
	if (!(cin >> T)) return 0;
	while (T--) {
		string s;
		cin >> s;
		cout << solveOne(s) << '\n';
	}
	return 0;
}
