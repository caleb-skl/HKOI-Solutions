// T024 Amida de Go II: minimum rungs to add so that M(a) = b.
// Only the token starting at a matters: existing rungs swap fixed
// positions, so the token's trajectory depends only on its own position.
// In each gap between consecutive existing rungs the token can be walked
// left/right at one added rung per step; an existing rung at position p
// swaps the tokens at p and p + 1. DP over rungs with a distance
// transform (|.| min-plus convolution) for each gap.
#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

vector<int> distTransform(const vector<int>& f) {
	int n = (int)f.size();
	vector<int> g = f;
	for (int i = 1; i < n; i++) g[i] = min(g[i], g[i - 1] + 1);
	for (int i = n - 2; i >= 0; i--) g[i] = min(g[i], g[i + 1] + 1);
	return g;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m;
	if (!(cin >> n >> m)) return 0;
	vector<pair<int, int>> rungs(m); // (q, p)
	for (int i = 0; i < m; i++) cin >> rungs[i].second >> rungs[i].first;
	sort(rungs.begin(), rungs.end());
	int a, b;
	cin >> a >> b;
	// dp[p] = min added rungs so the token is at position p (1-based)
	vector<int> dp(n + 2, INF);
	dp[a] = 0;
	dp = distTransform(dp); // gap before the first rung
	for (auto& [q, p] : rungs) {
		vector<int> ndp = dp;
		// the rung swaps positions p and p + 1
		ndp[p] = dp[p + 1];
		ndp[p + 1] = dp[p];
		dp = distTransform(ndp); // gap after this rung
	}
	cout << dp[b] << "\n";
	return 0;
}
