// NP2413 染色 (color)
// DP over positions keyed by w = the value of the most
// recent element of the colour NOT used by position i
// (0 = that colour unused). The pair (A_i, w) is a
// sufficient state: position i+1 scores iff its colour's
// most recent value equals A_{i+1}, which is A_i for the
// same colour and w for the other colour.
// Transitions (v = A_{i+1}, u = A_i):
//   same colour: every state gains (u == v ? v : 0) —
//     applied lazily as a uniform offset;
//   other colour: new state keyed u with value
//     max over w of (dp(w) + (w == v ? v : 0))
//     = max(global best, dp(v) + v).
// O(n + maxA) per test case.
#include <bits/stdc++.h>
using namespace std;
int main() {
	if (!freopen("color.in", "r", stdin)) return 0;
	if (!freopen("color.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	const long long NEG = (long long)-4e18;
	int T;
	if (!(cin >> T)) return 0;
	vector<long long> dp(1000001, NEG);
	vector<int> seen;
	seen.reserve(1024);
	while (T--) {
		int n;
		cin >> n;
		vector<int> A(n + 1);
		int mx = 0;
		for (int i = 1; i <= n; i++) { cin >> A[i]; mx = max(mx, A[i]); }
		seen.clear();
		auto touch = [&](int key) {
			if (dp[key] == NEG) seen.push_back(key);
		};
		// state after position 1: only key 0 (other colour unused) = 0
		dp[0] = 0;
		seen.push_back(0);
		long long add = 0;      // lazy uniform offset
		long long rawMax = 0;   // max of raw dp values
		for (int i = 1; i < n; i++) {
			int u = A[i], v = A[i + 1];
			// other-colour candidate from state values BEFORE this
			// step's same-colour bonus is applied
			long long cand = rawMax + add;
			if (dp[v] != NEG) cand = max(cand, dp[v] + add + v);
			if (u == v) add += v; // same-colour extension bonus for all states
			long long newActual = cand;
			if (dp[u] != NEG) newActual = max(newActual, dp[u] + add);
			touch(u);
			dp[u] = newActual - add;
			rawMax = max(rawMax, dp[u]);
		}
		cout << (rawMax + add) << "\n";
		for (int key : seen) dp[key] = NEG;
	}
	return 0;
}
