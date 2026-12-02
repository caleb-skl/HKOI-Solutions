// S032 Project
// Each process adds its weekly cost a to every week b..c. A
// difference array over weeks 1..1000 gives all weekly totals;
// output the maximum.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	if (!(cin >> n)) return 0;
	long long diff[1005] = {};
	for (int i = 0; i < n; i++) {
		int a, b, c;
		cin >> a >> b >> c;
		diff[b] += a;
		if (c + 1 <= 1000) diff[c + 1] -= a;
	}
	long long cur = 0, best = 0;
	for (int w = 1; w <= 1000; w++) {
		cur += diff[w];
		best = max(best, cur);
	}
	cout << best << "\n";
	return 0;
}
