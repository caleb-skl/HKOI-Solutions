// T994 01 string: count binary strings of length L with exactly M ones
// whose every prefix has at least as many ones as zeros.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int L, M, N;
	if (!(cin >> L >> M >> N)) return 0;
	// dp[balance][ones]
	vector<vector<long long>> dp(L + 2, vector<long long>(L + 2, 0)), ndp;
	dp[0][0] = 1;
	for (int i = 0; i < L; i++) {
		ndp.assign(L + 2, vector<long long>(L + 2, 0));
		for (int b = 0; b <= L; b++) for (int o = 0; o <= L; o++) if (dp[b][o]) {
			ndp[b + 1][o + 1] += dp[b][o];            // put 1
			if (b > 0) ndp[b - 1][o] += dp[b][o];     // put 0 (balance stays >= 0)
		}
		dp.swap(ndp);
	}
	long long ans = 0;
	for (int b = 0; b <= L; b++) ans += dp[b][M];
	cout << ans << "\n";
	return 0;
}
