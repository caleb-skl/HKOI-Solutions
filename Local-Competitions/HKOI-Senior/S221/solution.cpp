// S221 Hotel Rankings
// Group hotels by target rank. Within a group all final totals must be
// equal; groups must be strictly decreasing in final total as rank grows.
// Only increases are possible, each rating adds 1..K, so raising a hotel by
// d > 0 costs ceil(d / K) ratings (0 if d = 0). Processing groups from the
// lowest rank upward and giving each group the smallest feasible common
// total is optimal: every group's cost is nondecreasing in its total, and a
// smaller total only relaxes the constraint on the group above.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	long long K;
	if (!(cin >> N >> M >> K)) return 0;
	vector<long long> target(N);
	for (int i = 0; i < N; i++) cin >> target[i];
	vector<long long> tot(N, 0);
	for (int i = 0; i < M; i++) {
		int h; long long s;
		cin >> h >> s;
		tot[h - 1] += s;
	}
	// Group hotel indices by target rank value.
	map<long long, vector<int>> byRank;
	for (int i = 0; i < N; i++) byRank[target[i]].push_back(i);
	// Validate the rank pattern: groups in increasing rank order must have
	// ranks 1, 1 + size(prev groups), ... or the target is unachievable.
	vector<pair<long long, vector<int>>> groups(byRank.begin(), byRank.end());
	long long expect = 1;
	for (auto &g : groups) {
		if (g.first != expect) {
			cout << -1 << "\n";
			return 0;
		}
		expect += (long long)g.second.size();
	}
	long long answer = 0;
	long long belowTotal = -1; // final total of the group one rank lower
	for (int gi = (int)groups.size() - 1; gi >= 0; gi--) {
		long long mx = 0;
		for (int h : groups[gi].second) mx = max(mx, tot[h]);
		long long F = mx;
		if (belowTotal >= 0) F = max(F, belowTotal + 1);
		for (int h : groups[gi].second) {
			long long d = F - tot[h];
			if (d > 0) answer += (d + K - 1) / K;
		}
		belowTotal = F;
	}
	cout << answer << "\n";
	return 0;
}
