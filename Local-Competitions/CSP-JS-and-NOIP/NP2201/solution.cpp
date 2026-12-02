// NP2201 - Power
// Compute a^b with early stop: if the value exceeds 10^9 at any
// point, print -1. Binary exponentiation with capped products.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!freopen("pow.in", "r", stdin)) return 0;
	freopen("pow.out", "w", stdout);
	long long a, b;
	if (!(cin >> a >> b)) return 0;
	const long long LIM = 1000000000LL;
	auto mulCap = [&](long long x, long long y) -> long long {
		__int128 v = (__int128)x * y;
		return v > LIM ? LIM + 1 : (long long)v;
	};
	long long result = 1, base = a;
	long long e = b;
	while (e > 0) {
		if (e & 1) result = mulCap(result, base);
		e >>= 1;
		if (e) base = mulCap(base, base);
	}
	if (result > LIM) cout << -1 << "\n";
	else cout << result << "\n";
	return 0;
}
