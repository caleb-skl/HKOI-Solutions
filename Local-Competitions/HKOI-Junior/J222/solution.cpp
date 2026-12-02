// J222 Spicy Ramen: for a spiciness x in [0, R] the number of
// satisfied customers is #{A_i <= x} + #{B_i >= x}, a step function
// that increases by 1 at each A_i and decreases by 1 just after each
// B_i. Sweep the sorted events and add the lengths of the segments
// where the count is at least K.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	long long K, R;
	if (!(cin >> N >> M >> K >> R)) return 0;
	vector<pair<long long, long long>> ev; // (position, delta)
	ev.reserve(N + M);
	for (int i = 0; i < N; i++) { long long a; cin >> a; ev.push_back({a, +1}); }
	for (int i = 0; i < M; i++) { long long b; cin >> b; if (b + 1 <= R) ev.push_back({b + 1, -1}); }
	sort(ev.begin(), ev.end());
	long long cnt = M; // at x = 0 every B_i >= 0 counts; A_i == 0 handled by events at 0
	// events at position 0 must be applied before the segment starting at 0
	long long answer = 0;
	long long cur = 0;
	size_t idx = 0;
	// initial count at x = 0: #{B_i >= 0} = M plus #{A_i <= 0} added via events at 0
	while (idx < ev.size()) {
		long long pos = ev[idx].first;
		if (pos > R + 1) break;
		// segment [cur, min(pos, R+1) - 1] has the current count
		long long segEnd = min(pos, R + 1);
		if (segEnd > cur) {
			if (cnt >= K) answer += segEnd - cur;
			cur = segEnd;
		}
		if (pos > R) break;
		while (idx < ev.size() && ev[idx].first == pos) { cnt += ev[idx].second; idx++; }
	}
	if (cur <= R && cnt >= K) answer += (R + 1) - cur;
	cout << answer << "\n";
	return 0;
}
