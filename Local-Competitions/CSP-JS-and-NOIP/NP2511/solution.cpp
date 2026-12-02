// NP2511 社團招新 (club) - Variant B (the live, self-consistent
// version; see README about Variant A).
// 3 departments, n even, each department at most n/2 members,
// maximise total satisfaction.
// For a pivot department d and a count z, the best assignment
// with exactly z members in d is: the z members with the
// largest gain a[i][d] - max(a[i][other two]) go to d, and
// every other member goes to their better of the other two
// departments (worth b_i each). That candidate is feasible
// iff the induced split of the rest respects the n/2 caps,
// which is checked incrementally while sweeping z in gain
// order. Some (d, z) always attains the optimum: if an
// optimum has a department with exactly n/2 members, pivoting
// it with z = n/2 leaves only n/2 members for the rest, so
// the caps are automatic; otherwise the unconstrained
// per-member argmax assignment is optimal, and it equals the
// candidate for any pivot with z = that department's argmax
// count (its top gains are exactly its argmax members, up to
// zero-gain ties, which can only shrink the rest's counts).
#include <bits/stdc++.h>
using namespace std;
int main() {
	if (!freopen("club.in", "r", stdin)) return 0;
	if (!freopen("club.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t;
	if (!(cin >> t)) return 0;
	while (t--) {
		int n;
		cin >> n;
		vector<array<int, 3>> a(n);
		for (int i = 0; i < n; i++) cin >> a[i][0] >> a[i][1] >> a[i][2];
		int cap = n / 2;
		long long answer = 0;
		struct Item { int gain; int bestOther; };
		vector<Item> items(n);
		vector<int> order(n);
		iota(order.begin(), order.end(), 0);
		for (int d = 0; d < 3; d++) {
			int o1 = (d + 1) % 3, o2 = (d + 2) % 3;
			long long sumB = 0;
			int cnt[3] = {0, 0, 0};
			for (int i = 0; i < n; i++) {
				int bo = a[i][o1] >= a[i][o2] ? o1 : o2;
				items[i] = {a[i][d] - a[i][bo], bo};
				sumB += a[i][bo];
				cnt[bo]++;
			}
			sort(order.begin(), order.end(), [&](int x, int y) { return items[x].gain > items[y].gain; });
			long long gainSum = 0;
			// z = 0 candidate
			if (cnt[o1] <= cap && cnt[o2] <= cap) answer = max(answer, sumB);
			for (int z = 1; z <= cap; z++) {
				int i = order[z - 1];
				gainSum += items[i].gain;
				cnt[items[i].bestOther]--;
				if (cnt[o1] <= cap && cnt[o2] <= cap)
					answer = max(answer, sumB + gainSum);
			}
		}
		cout << answer << "\n";
	}
	return 0;
}
