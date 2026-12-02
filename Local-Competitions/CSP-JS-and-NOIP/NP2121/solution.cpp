// NP2121 - Counting (number)
// x is unreportable iff some divisor of x contains the
// digit 7 in decimal. Sieve: for every y containing a 7,
// mark all multiples of y as bad. Queries: bad[x] -> -1,
// otherwise the next good integer after x. The sieve
// limit 2*10^7 comfortably covers the next good number
// for every x <= 10^7 (the longest bad runs are the
// blocks [7*10^j, 8*10^j), all below the limit).
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!freopen("number.in", "r", stdin)) return 0;
	freopen("number.out", "w", stdout);
	const int LIM = 20000000;
	vector<char> has7(LIM + 1, 0), bad(LIM + 1, 0);
	for (int i = 1; i <= LIM; i++) has7[i] = (has7[i / 10] || i % 10 == 7);
	for (int y = 1; y <= LIM; y++) {
		if (!has7[y]) continue;
		for (int mm = y; mm <= LIM; mm += y) bad[mm] = 1;
	}
	vector<int> nxt(LIM + 2, INT_MAX);
	int cur = INT_MAX;
	for (int i = LIM; i >= 1; i--) {
		nxt[i] = cur;
		if (!bad[i]) cur = i;
	}
	int T;
	if (!(cin >> T)) return 0;
	while (T--) {
		int x;
		cin >> x;
		if (bad[x]) cout << -1 << '\n';
		else cout << nxt[x] << '\n';
	}
	return 0;
}
