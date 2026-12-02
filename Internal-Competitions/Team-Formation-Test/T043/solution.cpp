// T043 Need for Speed: multiple-choice knapsack. In each room, disarming
// k bombs costs the unlock time plus the k cheapest bomb times.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, T;
	if (!(cin >> N >> T)) return 0;
	vector<int> dp(T + 1, 0), ndp(T + 1, 0);
	for (int i = 0; i < N; i++) {
		int L, M;
		cin >> L >> M;
		vector<int> b(M);
		for (int j = 0; j < M; j++) cin >> b[j];
		sort(b.begin(), b.end());
		vector<int> cost(M + 1, 0); // cost[k] = time to disarm k bombs in this room
		for (int k = 1; k <= M; k++) cost[k] = cost[k - 1] + b[k - 1];
		for (int k = 1; k <= M; k++) cost[k] += L;
		ndp = dp;
		for (int t = 0; t <= T; t++) {
			for (int k = 1; k <= M && cost[k] <= t; k++)
				ndp[t] = max(ndp[t], dp[t - cost[k]] + k);
		}
		dp.swap(ndp);
	}
	int ans = 0;
	for (int t = 0; t <= T; t++) ans = max(ans, dp[t]);
	cout << ans << "\n";
	return 0;
}
