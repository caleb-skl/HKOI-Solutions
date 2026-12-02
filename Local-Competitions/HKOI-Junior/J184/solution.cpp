// J184 Mysterious Area: a bird flies at height y, reversing and
// dropping 1 whenever the next cell would be a pillar cell. Pillars
// stand at x = 3i with heights a permutation of 1..N. Every bump
// lowers y by 1, so there are at most N bumps. At height y the
// blocking pillars are exactly those with H >= y; keep their
// x-coordinates in an ordered set, inserting the pillar of height y
// each time y drops, and jump leg by leg. The traversed count
// includes the starting cell and each bump-down cell, but not the
// terminal x = 0 / y = 0 cell.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<int> inv(N + 1);
	for (int i = 1; i <= N; i++) {
		int h;
		cin >> h;
		inv[h] = i;
	}
	set<long long> active;
	active.insert(3LL * inv[N]);
	long long x = 1, y = N, cnt = 1;
	int dir = 1;
	while (true) {
		if (dir == 1) {
			auto it = active.upper_bound(x);
			long long a = *it; // the height-N pillar always blocks
			cnt += (a - 1) - x;
			x = a - 1;
			y -= 1;
			if (y == 0) {
				cout << "DROP\n" << x << "\n" << cnt << "\n";
				return 0;
			}
			cnt += 1; // the bump-down cell
			active.insert(3LL * inv[y]);
			dir = -1;
		} else {
			auto it = active.lower_bound(x);
			if (it == active.begin()) {
				cnt += x - 1;
				cout << "ESCAPE\n" << y << "\n" << cnt << "\n";
				return 0;
			}
			--it;
			long long a = *it;
			cnt += x - (a + 1);
			x = a + 1;
			y -= 1;
			if (y == 0) {
				cout << "DROP\n" << x << "\n" << cnt << "\n";
				return 0;
			}
			cnt += 1;
			active.insert(3LL * inv[y]);
			dir = 1;
		}
	}
}
