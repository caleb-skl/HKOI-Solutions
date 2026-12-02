// NP2302 公路 (road)
// Greedy with next-cheaper lookahead: at station i, any
// fuel bought later at a station with price >= a_i
// (before the next cheaper station) can be shifted to i
// without harm, so buy at i exactly enough whole litres
// to reach the next station with a_j < a_i (or station
// n), rounding up. Next-cheaper via a monotone stack.
#include <bits/stdc++.h>
using namespace std;
int main() {
	if (!freopen("road.in", "r", stdin)) return 0;
	if (!freopen("road.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	long long d;
	if (!(cin >> n >> d)) return 0;
	vector<long long> v(n + 2, 0), a(n + 2, 0), pos(n + 2, 0);
	for (int i = 1; i < n; i++) cin >> v[i];
	for (int i = 1; i <= n; i++) cin >> a[i];
	for (int i = 2; i <= n; i++) pos[i] = pos[i - 1] + v[i - 1];
	vector<int> nxt(n + 2, n), stack;
	for (int i = n; i >= 1; i--) {
		while (!stack.empty() && a[stack.back()] >= a[i]) stack.pop_back();
		nxt[i] = stack.empty() ? n : stack.back();
		stack.push_back(i);
	}
	long long range = 0, cost = 0;
	for (int i = 1; i < n; i++) {
		long long need = pos[nxt[i]] - pos[i];
		if (range < need) {
			long long buy = (need - range + d - 1) / d;
			cost += buy * a[i];
			range += buy * d;
		}
		range -= v[i];
	}
	cout << cost << "\n";
	return 0;
}
