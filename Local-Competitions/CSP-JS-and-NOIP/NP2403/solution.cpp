// NP2403 小木棍 (sticks)
// Seven-segment costs: 0:6 1:2 2:5 3:5 4:4 5:5 6:6 7:3 8:7 9:6.
// Smallest positive integer (no leading zero) using exactly
// n sticks: fewest digits first (L = ceil(n/7), since a digit
// costs at most 7), then lexicographically smallest. Every
// cost in [2, 7] is realised by some digit, so with rem
// positions left any total in [2*rem, 7*rem] is achievable
// and the greedy feasibility test is just that range check.
#include <bits/stdc++.h>
using namespace std;
int main() {
	if (!freopen("sticks.in", "r", stdin)) return 0;
	if (!freopen("sticks.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	const int cost[10] = {6, 2, 5, 5, 4, 5, 6, 3, 7, 6};
	int T;
	if (!(cin >> T)) return 0;
	while (T--) {
		int n;
		cin >> n;
		if (n == 1) {
			cout << -1 << '\n';
			continue;
		}
		int L = (n + 6) / 7;
		string ans;
		int rem = n;
		for (int pos = 0; pos < L; pos++) {
			int left = L - pos - 1;
			for (int d = (pos == 0 ? 1 : 0); d <= 9; d++) {
				int c = cost[d];
				if (c > rem) continue;
				int rest = rem - c;
				if (rest >= 2 * left && rest <= 7 * left) {
					ans.push_back(char('0' + d));
					rem = rest;
					break;
				}
			}
		}
		cout << ans << '\n';
	}
	return 0;
}
