// NP2204 - Rising Point Sequence
// A chain through given points p1, ..., pt in coordinatewise
// non-decreasing order needs (manhattan(p_i, p_{i+1}) - 1)
// added points strictly between consecutive given points,
// and any leftover added points can extend the chain at
// either end. So the answer is max{ t + k : some t-chain of
// given points has internal added cost <= k }.
// dp[i][t] = minimum internal added cost of a chain of t
// given points ending at point i, points sorted by (x, y).
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!freopen("point.in", "r", stdin)) return 0;
	freopen("point.out", "w", stdout);
	int n, k;
	if (!(cin >> n >> k)) return 0;
	vector<long long> xs(n), ys(n);
	for (int i = 0; i < n; i++) cin >> xs[i] >> ys[i];
	vector<int> idx(n);
	iota(idx.begin(), idx.end(), 0);
	sort(idx.begin(), idx.end(), [&](int a, int b) {
		if (xs[a] != xs[b]) return xs[a] < xs[b];
		return ys[a] < ys[b];
	});
	vector<long long> X(n), Y(n);
	for (int i = 0; i < n; i++) { X[i] = xs[idx[i]]; Y[i] = ys[idx[i]]; }
	const int INF = 1e9;
	vector<vector<int>> dp(n, vector<int>(n + 1, INF));
	int best = 0;
	for (int i = 0; i < n; i++) {
		dp[i][1] = 0;
		best = max(best, 1);
		for (int j = 0; j < i; j++) {
			if (Y[j] > Y[i]) continue; // X[j] <= X[i] by sorting
			long long dist = (X[i] - X[j]) + (Y[i] - Y[j]);
			int cost = (int)(dist - 1);
			for (int t = 2; t <= n; t++) {
				if (dp[j][t - 1] == INF) continue;
				dp[i][t] = min(dp[i][t], dp[j][t - 1] + cost);
			}
		}
		for (int t = 1; t <= n; t++)
			if (dp[i][t] <= k) best = max(best, t);
	}
	cout << best + k << "\n";
	return 0;
}
