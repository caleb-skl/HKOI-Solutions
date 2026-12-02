// NP2521 糖果店 (candy)
// Type i alternates x_i, y_i, x_i, ... Buying from type i
// decomposes into pairs costing x_i + y_i (2 candies) plus
// at most one single costing x_i. Pairs are unlimited, so
// every pair should come from a cheapest-pair type (cost
// P = min(x_i + y_i)); singles are at most one per type, so
// for s singles take the s cheapest x_i. Maximise
// s + 2 * floor((m - pref[s]) / P) over s.
#include <bits/stdc++.h>
using namespace std;
int main() {
	if (!freopen("candy.in", "r", stdin)) return 0;
	if (!freopen("candy.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	long long m;
	if (!(cin >> n >> m)) return 0;
	vector<long long> xs(n);
	long long P = LLONG_MAX;
	for (int i = 0; i < n; i++) {
		long long x, y;
		cin >> x >> y;
		xs[i] = x;
		P = min(P, x + y);
	}
	sort(xs.begin(), xs.end());
	long long pref = 0, ans = 0;
	for (int s = 0; s <= n; s++) {
		if (pref > m) break;
		ans = max(ans, (long long)s + 2 * ((m - pref) / P));
		if (s < n) pref += xs[s];
	}
	cout << ans << "\n";
	return 0;
}
