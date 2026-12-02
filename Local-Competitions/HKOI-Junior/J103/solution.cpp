// J103 Insect Galore: activity patterns from the statement --
// bees in odd years; cicadae in years y = 2002 (mod 3); beetles
// when (y - 2001) mod 4 is 0 or 1; butterflies in years
// 2001 + (k-1)(k+2)/2 for k = 1, 2, ... (active one year, then
// hibernating 1, 2, 3, ... years). The first three patterns have
// joint period 12; butterfly years modulo 12 repeat with period
// 24 in k, so it suffices to check one 12-year window from 2010
// (for the no-butterfly best) and the first 24 butterfly years
// from 2010 onward, then take the best total, earliest on ties.
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	i64 B, C, E, F;
	if (!(cin >> B >> C >> E >> F)) return 0;
	auto base = [&](i64 y) -> i64 {
		i64 t = 0;
		if (y % 2 == 1) t += B;
		if ((y - 2002) % 3 == 0) t += C;
		i64 m = (y - 2001) % 4;
		if (m == 0 || m == 1) t += E;
		return t;
	};
	i64 bestVal = -1, bestYear = 2010;
	// no-butterfly candidates: one full period
	for (i64 y = 2010; y < 2022; y++) {
		i64 v = base(y);
		if (v > bestVal) { bestVal = v; bestYear = y; }
	}
	// butterfly years: a_k = 2001 + (k-1)(k+2)/2 >= 2010 from k = 4
	for (i64 k = 4; k < 4 + 24; k++) {
		i64 y = 2001 + (k - 1) * (k + 2) / 2;
		i64 v = base(y) + F;
		if (v > bestVal || (v == bestVal && y < bestYear)) {
			bestVal = v;
			bestYear = y;
		}
	}
	cout << bestYear << ' ' << bestVal << "\n";
	return 0;
}
