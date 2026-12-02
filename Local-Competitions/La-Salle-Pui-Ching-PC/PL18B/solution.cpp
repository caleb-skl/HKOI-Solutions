// PL18B Bob the Builder
// f_i is the LAST position where the average drop rate
// from i attains its minimum. In an optimal design the
// exciting points form a chain of segments with strictly
// increasing average drop rates r_1 < ... < r_k in [0,1],
// drops front-loaded inside each segment; a segment of
// rate a/b (reduced) needs length at least b, so the
// cheapest rates are those with smallest reduced
// denominators (denominator d occurs phi(d) times, plus
// both 0 and 1 for d = 1). Take the k cheapest rates
// whose total denominator sum S(k) <= N, build the
// segments in increasing rate order, and pad the final
// rate-1 segment with the leftover length.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long N;
	if (!(cin >> N)) return 0;
	struct Frac { long long a, b; }; // value a/b, cost b
	vector<Frac> items;
	for (long long b = 1; ; b++) {
		for (long long a = 0; a <= b; a++) {
			if (std::gcd(a, b) != 1) continue;
			items.push_back({a, b});
		}
		// enough items once total cheapest cost exceeds N
		vector<Frac> sorted = items;
		sort(sorted.begin(), sorted.end(), [](const Frac& x, const Frac& y) {
			if (x.b != y.b) return x.b < y.b;
			return x.a * y.b < y.a * x.b;
		});
		long long cum = 0;
		bool over = false;
		for (auto& f : sorted) { cum += f.b; if (cum > N) { over = true; break; } }
		if (over) break;
	}
	sort(items.begin(), items.end(), [](const Frac& x, const Frac& y) {
		if (x.b != y.b) return x.b < y.b;
		return x.a * y.b < y.a * x.b;
	});
	vector<Frac> chosen;
	long long cum = 0;
	for (auto& f : items) {
		if (cum + f.b > N) break;
		cum += f.b;
		chosen.push_back(f);
	}
	long long k = (long long)chosen.size();
	// order chosen by value
	sort(chosen.begin(), chosen.end(), [](const Frac& x, const Frac& y) {
		return x.a * y.b < y.a * x.b;
	});
	long long extra = N - cum;
	// segments: (length, drops); pad the last one (rate 1
	// stays rate 1; the rate 0 segment, only when k == 1,
	// stays flat)
	vector<pair<long long, long long>> segs;
	for (auto& f : chosen) segs.push_back({f.b, f.a});
	if (segs.back().second == segs.back().first) segs.back().second += extra;
	segs.back().first += extra;
	long long H0 = 0;
	for (auto& s : segs) H0 += s.second;
	cout << k << "\n";
	long long h = H0;
	cout << h;
	for (auto& s : segs) {
		for (long long step = 0; step < s.first; step++) {
			if (step < s.second) h--;
			cout << ' ' << h;
		}
	}
	cout << "\n";
	return 0;
}
