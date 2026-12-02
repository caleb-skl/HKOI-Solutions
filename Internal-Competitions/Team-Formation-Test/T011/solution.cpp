// T011 Game of Life: standard Life (B3/S23) on an infinite board,
// simulated sparsely from the given live cells for n - 1 steps.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int k;
	if (!(cin >> k)) return 0;
	set<pair<int, int>> live;
	for (int i = 0; i < k; i++) {
		int x, y;
		cin >> x >> y;
		live.insert({x, y});
	}
	int n;
	cin >> n;
	for (int step = 1; step < n; step++) {
		map<pair<int, int>, int> cnt;
		for (auto& p : live) {
			for (int dx = -1; dx <= 1; dx++) for (int dy = -1; dy <= 1; dy++) {
				if (dx == 0 && dy == 0) continue;
				cnt[{p.first + dx, p.second + dy}]++;
			}
		}
		set<pair<int, int>> next;
		for (auto& kv : cnt) {
			int c = kv.second;
			if (c == 3 || (c == 2 && live.count(kv.first))) next.insert(kv.first);
		}
		live.swap(next);
	}
	cout << live.size() << "\n";
	for (auto& p : live) cout << p.first << ' ' << p.second << "\n";
	return 0;
}
