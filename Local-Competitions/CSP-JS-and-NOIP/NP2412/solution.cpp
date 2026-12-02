// NP2412 超速檢測 (detect)
// Car i speeds at position p iff v_i^2 + 2 a_i (p - d_i)
// > V^2, i.e. 2 a_i (p - d_i) > V^2 - v_i^2 — one integer
// inequality for every sign of a_i (no floating point).
// The car passes exactly the detectors in [d_i, L]; the
// predicate is monotone in p (increasing for a_i > 0,
// decreasing for a_i < 0), so each car's speeding
// detectors form a contiguous index interval [l_i, r_i],
// found by binary search. Part 1 counts nonempty
// intervals. Part 2 is the classic minimum-points
// hitting set over those intervals (greedy by right
// endpoint); answer = m - points.
#include <bits/stdc++.h>
using namespace std;
int main() {
	if (!freopen("detect.in", "r", stdin)) return 0;
	if (!freopen("detect.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int T;
	if (!(cin >> T)) return 0;
	while (T--) {
		int n, m;
		long long L, V;
		cin >> n >> m >> L >> V;
		struct Car { long long d, v, a; };
		vector<Car> cars(n);
		for (int i = 0; i < n; i++) cin >> cars[i].d >> cars[i].v >> cars[i].a;
		vector<long long> p(m);
		for (int j = 0; j < m; j++) cin >> p[j];
		long long V2 = V * V;
		vector<pair<int, int>> segs;
		for (auto &c : cars) {
			int lo = lower_bound(p.begin(), p.end(), c.d) - p.begin(); // first passed
			int hi = m - 1; // all p_j <= L, and car reaches any detector where it can speed
			if (lo > hi) continue;
			long long C = V2 - c.v * c.v;
			auto speeds = [&](long long pos) {
				return 2 * c.a * (pos - c.d) > C;
			};
			int l = -1, r = -1;
			if (c.a == 0) {
				if (c.v > V) { l = lo; r = hi; }
			} else if (c.a > 0) {
				// first index in [lo, hi] with speeds(p) true
				int a1 = lo, b1 = hi, ans = hi + 1;
				while (a1 <= b1) {
					int mid = (a1 + b1) / 2;
					if (speeds(p[mid])) { ans = mid; b1 = mid - 1; }
					else a1 = mid + 1;
				}
				if (ans <= hi) { l = ans; r = hi; }
			} else {
				// last index in [lo, hi] with speeds(p) true
				int a1 = lo, b1 = hi, ans = lo - 1;
				while (a1 <= b1) {
					int mid = (a1 + b1) / 2;
					if (speeds(p[mid])) { ans = mid; a1 = mid + 1; }
					else b1 = mid - 1;
				}
				if (ans >= lo) { l = lo; r = ans; }
			}
			if (l >= 0) segs.push_back({l, r});
		}
		long long caught = (long long)segs.size();
		sort(segs.begin(), segs.end(), [](const pair<int,int> &x, const pair<int,int> &y) {
			return x.second < y.second;
		});
		long long points = 0;
		int last = -1;
		for (auto &s : segs) {
			if (last < s.first) {
				points++;
				last = s.second;
			}
		}
		cout << caught << ' ' << (m - points) << "\n";
	}
	return 0;
}
