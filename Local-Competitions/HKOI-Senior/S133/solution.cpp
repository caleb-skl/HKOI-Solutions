// S133 TB
// Minimise (max y) / (sum x) choosing one item per group. For a bound
// v, the best sum using only items with y <= v is S(v) = sum over
// groups of the group's max x among items with y <= v; the optimum is
// min over feasible v of v / S(v). Sweep v over all item y values in
// increasing order, maintaining each group's current max x.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	struct Item { int y, g, x; };
	vector<Item> items;
	items.reserve((size_t)N * M);
	for (int g = 0; g < N; g++)
		for (int j = 0; j < M; j++) {
			int x, y; cin >> x >> y;
			items.push_back({y, g, x});
		}
	sort(items.begin(), items.end(), [](const Item &a, const Item &b) { return a.y < b.y; });
	vector<int> curMax(N, 0);
	long long curSum = 0;
	int covered = 0;
	double ans = 1e100;
	size_t i = 0;
	while (i < items.size()) {
		size_t j = i;
		while (j < items.size() && items[j].y == items[i].y) {
			auto &it = items[j];
			if (it.x > curMax[it.g]) {
				if (curMax[it.g] == 0 && covered < N) {
					// group may already be covered with max 0? x >= 1, so 0 means uncovered
				}
				curSum += it.x - curMax[it.g];
				if (curMax[it.g] == 0) covered++;
				curMax[it.g] = it.x;
			}
			j++;
		}
		if (covered == N) ans = min(ans, (double)items[i].y / (double)curSum);
		i = j;
	}
	cout.setf(ios::fixed); cout << setprecision(6) << ans << "\n";
	return 0;
}
