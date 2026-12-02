// J181 Wings and Nuggets: four modes. Modes 1/3: minimum cost to
// buy at least X items from packs (2, 4) or (4, 6, 9) -- DP for the
// exact minimum cost of each item count up to X + maxpack, then take
// the minimum over counts >= X. Modes 2/4: maximum items buyable
// with at most Y dollars -- DP for the maximum item count at each
// exact cost up to Y. Bounds are small (X <= 100, Y <= 10000).
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int mode;
	if (!(cin >> mode)) return 0;
	const int INF = 1e9;
	if (mode == 1 || mode == 3) {
		vector<pair<int, int>> packs; // (items, price)
		if (mode == 1) {
			int w2, w4; cin >> w2 >> w4;
			packs = {{2, w2}, {4, w4}};
		} else {
			int n4, n6, n9; cin >> n4 >> n6 >> n9;
			packs = {{4, n4}, {6, n6}, {9, n9}};
		}
		int X; cin >> X;
		int mx = 0;
		for (auto& p : packs) mx = max(mx, p.first);
		int LIM = X + mx;
		vector<int> dp(LIM + 1, INF);
		dp[0] = 0;
		for (int v = 0; v <= LIM; v++) if (dp[v] < INF)
			for (auto& p : packs) if (v + p.first <= LIM)
				dp[v + p.first] = min(dp[v + p.first], dp[v] + p.second);
		int ans = INF;
		for (int v = X; v <= LIM; v++) ans = min(ans, dp[v]);
		cout << ans << "\n";
	} else {
		vector<pair<int, int>> packs;
		if (mode == 2) {
			int w2, w4; cin >> w2 >> w4;
			packs = {{2, w2}, {4, w4}};
		} else {
			int n4, n6, n9; cin >> n4 >> n6 >> n9;
			packs = {{4, n4}, {6, n6}, {9, n9}};
		}
		int Y; cin >> Y;
		vector<int> dp(Y + 1, -INF);
		dp[0] = 0;
		for (int c = 0; c <= Y; c++) if (dp[c] > -INF)
			for (auto& p : packs) if (c + p.second <= Y)
				dp[c + p.second] = max(dp[c + p.second], dp[c] + p.first);
		int ans = 0;
		for (int c = 0; c <= Y; c++) ans = max(ans, dp[c]);
		cout << ans << "\n";
	}
	return 0;
}
