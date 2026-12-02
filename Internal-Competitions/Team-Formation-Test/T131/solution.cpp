// T131 Fun Enumeration
// Start with s resources and no villagers. Each second every villager
// produces p resources (gathered at the end of the second); at most
// one villager per second may be produced, costing c, requiring stock
// >= c at the start of the second and arriving at its end. Minimise
// the time until the stock reaches e.
// For a fixed final villager count k the fastest build is greedy:
// produce each villager as early as affordable (the wait to afford
// the next one is a ceiling division; during the production second
// the existing villagers still produce). The answer is the minimum
// over k of buildTime(k) + ceil((e - stock_k) / (k * p)), iterating k
// while buildTime(k) stays below the best answer found. (Validated
// against exhaustive search on small instances.)
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
using i128 = __int128_t;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int64 s, e, c, p;
	if (!(cin >> s >> e >> c >> p)) return 0;
	const i128 INF = (i128)1 << 120;
	i128 best = INF;
	i128 stock = s, t = 0;
	int64 v = 0;
	while (true) {
		if (v >= 1) {
			if (stock >= e) best = min(best, t);
			else {
				i128 rate = (i128)v * p;
				int64 wait = (int64)(((i128)e - stock + rate - 1) / rate);
				best = min(best, t + wait);
			}
		}
		if (t >= best) break;
		// build one more villager as early as possible
		if (stock < c) {
			if (v == 0) break; // cannot happen (c <= s), safety net
			i128 rate = (i128)v * p;
			i128 w = ((i128)c - stock + rate - 1) / rate;
			if (t + w >= best) break; // finishing this villager cannot help
			t += w;
			stock += w * rate;
			if (stock > (i128)4e18) stock = (i128)4e18;
		}
		stock = stock - c + (i128)v * p;
		if (stock > (i128)4e18) stock = (i128)4e18;
		t += 1;
		v += 1;
	}
	cout << (int64)best << "\n";
	return 0;
}
