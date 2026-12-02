// PL17I Inverted Signs
// Negating [L, R] leaves every interior edge |H_{i+1} - H_i|
// unchanged (both endpoints negated); only the boundary
// edges (L-1, L) and (R, R+1) change, to |a + b| from
// |a - b|. So minimise f(L) + g(R) over L <= R, where
// f(L) = |H_{L-1} + H_L| - |H_{L-1} - H_L| (0 if L = 1),
// g(R) = |H_R + H_{R+1}| - |H_R - H_{R+1}| (0 if R = N),
// via suffix minima of g. O(N).
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<long long> H(N + 2, 0);
	for (int i = 1; i <= N; i++) cin >> H[i];
	long long total = 0;
	for (int i = 1; i < N; i++) total += llabs(H[i + 1] - H[i]);
	vector<long long> g(N + 2, 0), suf(N + 3, (long long)4e18);
	for (int R = 1; R <= N; R++) {
		if (R < N) g[R] = llabs(H[R] + H[R + 1]) - llabs(H[R] - H[R + 1]);
		else g[R] = 0;
	}
	for (int R = N; R >= 1; R--) suf[R] = min(g[R], suf[R + 1]);
	long long best = (long long)4e18;
	for (int L = 1; L <= N; L++) {
		long long f = 0;
		if (L > 1) f = llabs(H[L - 1] + H[L]) - llabs(H[L - 1] - H[L]);
		best = min(best, f + suf[L]);
	}
	cout << (total + best) << "\n";
	return 0;
}
