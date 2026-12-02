// S164 Alice's Meal
// Satisfaction of the window starting at s is W(s) = sum_{i=1..K} i*D[s+i-1].
// Sliding: W(s+1) = W(s) - (sum of D over the window) + K * D[s+K].
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, K;
	if (!(cin >> N >> K)) return 0;
	vector<long long> D(N);
	for (int i = 0; i < N; i++) cin >> D[i];
	long long W = 0, S = 0;
	for (int i = 0; i < K; i++) {
		W += (long long)(i + 1) * D[i];
		S += D[i];
	}
	long long ans = W;
	for (int s = 0; s + K < N; s++) {
		W = W - S + (long long)K * D[s + K];
		S += D[s + K] - D[s];
		ans = max(ans, W);
	}
	cout << ans << "\n";
	return 0;
}
