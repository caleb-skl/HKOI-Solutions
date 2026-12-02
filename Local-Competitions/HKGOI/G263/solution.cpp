// G263 Screws
// One driver of size y serves a group iff every screw size in
// it lies in [y - K, y + K], i.e. iff max - min <= 2K inside
// the group. Feasibility of a segment is hereditary (shrinking
// a segment cannot increase max - min), so the greedy that
// extends each group as far right as possible uses the fewest
// groups; the answer is groups - 1 swaps.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	long long K;
	if (!(cin >> N >> K)) return 0;
	long long lim = 2 * K;
	long long mn = (long long)4e18, mx = -(long long)4e18;
	long long groups = 0;
	for (int i = 0; i < N; i++) {
		long long d; cin >> d;
		if (i == 0 || max(mx, d) - min(mn, d) > lim) {
			groups++;
			mn = mx = d;
		} else {
			mn = min(mn, d);
			mx = max(mx, d);
		}
	}
	cout << groups - 1 << "\n";
	return 0;
}
