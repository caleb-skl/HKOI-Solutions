// S144 Pharmaceutical Company
// Shift s (0 <= s <= T): synthesis window is s hours, capsuling window
// is T - s hours (as pinned by the samples: s = 14, T = 20 gives 12
// working synthesis hours and 4 working capsuling hours).
// powder(s) = sum_i floor(max(0, s - Px - Qx) / Ta_i)   (nondecreasing)
// capac(s)  = sum_j floor(max(0, T - s - Py - Qy) / Tb_j) (nonincreasing)
// medicine(s) = min(powder, capac). powder - capac is nondecreasing,
// so the maximum of the min sits at the crossing; then the smallest s
// attaining it is the first s with powder(s) >= answer.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long T;
	int X, Y;
	if (!(cin >> T >> X >> Y)) return 0;
	long long Px, Qx, Py, Qy;
	cin >> Px >> Qx >> Py >> Qy;
	vector<long long> Ta(X), Tb(Y);
	for (auto &v : Ta) cin >> v;
	for (auto &v : Tb) cin >> v;
	auto powder = [&](long long s) {
		long long h = s - Px - Qx;
		if (h <= 0) return 0LL;
		__int128 tot = 0;
		for (long long a : Ta) tot += h / a;
		return (long long)tot;
	};
	auto capac = [&](long long s) {
		long long h = (T - s) - Py - Qy;
		if (h <= 0) return 0LL;
		__int128 tot = 0;
		for (long long b : Tb) tot += h / b;
		return (long long)tot;
	};
	// crossing: first s in [0, T] with powder(s) >= capac(s)
	long long lo = 0, hi = T;
	while (lo < hi) {
		long long mid = lo + (hi - lo) / 2;
		if (powder(mid) >= capac(mid)) hi = mid;
		else lo = mid + 1;
	}
	long long best = 0;
	for (long long s = max(0LL, lo - 1); s <= min(T, lo + 1); s++)
		best = max(best, min(powder(s), capac(s)));
	// smallest s with min(powder, capac) == best: equivalent to
	// powder(s) >= best and capac(s) >= best; take first s with
	// powder(s) >= best (capac there is >= best by optimality).
	long long lo2 = 0, hi2 = T;
	while (lo2 < hi2) {
		long long mid = lo2 + (hi2 - lo2) / 2;
		if (powder(mid) >= best) hi2 = mid;
		else lo2 = mid + 1;
	}
	cout << lo2 << "\n" << best << "\n";
	return 0;
}
