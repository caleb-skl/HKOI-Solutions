// S001 Equal Sum
// For each of the two sets, find a subset summing to K (any one).
// DP over the elements x sums 0..K (reachable[i][s] = some subset
// of the first i elements sums to s), then walk back to recover
// one subset; elements are printed in input order. The statement
// gives no output format for the no-solution case; two empty
// lines are printed then (test data presumably always admits a
// solution - note K > 30*255 = 7650 is unreachable anyway).
#include <bits/stdc++.h>
using namespace std;
static vector<int> subsetSum(const vector<int> &a, int K) {
	int M = (int)a.size();
	vector<vector<char>> dp(M + 1, vector<char>(K + 1, 0));
	dp[0][0] = 1;
	for (int i = 1; i <= M; i++) {
		dp[i] = dp[i - 1];
		for (int s = a[i - 1]; s <= K; s++)
			if (dp[i - 1][s - a[i - 1]]) dp[i][s] = 1;
	}
	if (!dp[M][K]) return {};
	vector<int> out;
	int s = K;
	for (int i = M; i >= 1; i--) {
		if (dp[i - 1][s]) continue; // element i not used
		out.push_back(a[i - 1]);    // element i used
		s -= a[i - 1];
	}
	reverse(out.begin(), out.end());
	return out;
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int K;
	if (!(cin >> K)) return 0;
	for (int setIdx = 0; setIdx < 2; setIdx++) {
		int M;
		cin >> M;
		vector<int> a(M);
		for (auto &x : a) cin >> x;
		vector<int> sub = subsetSum(a, K);
		for (size_t i = 0; i < sub.size(); i++) {
			if (i) cout << ' ';
			cout << sub[i];
		}
		cout << "\n";
	}
	return 0;
}
