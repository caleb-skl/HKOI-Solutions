// NP2001 - Excellent Decomposition
// A sum of distinct powers of 2 with positive exponents is
// even, and every even n has its binary expansion using
// only powers >= 2. Odd n is impossible.
#include <bits/stdc++.h>
using namespace std;

int main() {
	if (!freopen("power.in", "r", stdin)) return 0;
	if (!freopen("power.out", "w", stdout)) return 0;
	long long n;
	if (!(cin >> n)) return 0;
	if (n % 2 != 0) {
		cout << -1 << "\n";
		return 0;
	}
	bool first = true;
	for (int e = 60; e >= 1; e--) {
		if (n & (1LL << e)) {
			if (!first) cout << ' ';
			cout << (1LL << e);
			first = false;
		}
	}
	cout << "\n";
	return 0;
}
