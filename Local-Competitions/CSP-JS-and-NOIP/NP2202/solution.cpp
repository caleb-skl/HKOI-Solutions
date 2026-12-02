// NP2202 - Decode
// From p*q = n and (p-1)(q-1) = e*d - 1 follows
// p + q = n - e*d + 2 = m (given: 1 <= m <= 10^9).
// So p, q are roots of t^2 - m t + n = 0: the discriminant
// D = m^2 - 4n must be a non-negative perfect square with the
// same parity as m, giving p = (m - sqrt(D)) / 2 >= 1.
#include <bits/stdc++.h>
using namespace std;
using i128 = __int128_t;

static long long isqrt128(i128 x) {
	if (x <= 0) return 0;
	long double d = (long double)x;
	long long r = (long long)sqrt(d);
	while ((i128)(r + 1) * (r + 1) <= x) r++;
	while ((i128)r * r > x) r--;
	return r;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!freopen("decode.in", "r", stdin)) return 0;
	freopen("decode.out", "w", stdout);
	int k;
	if (!(cin >> k)) return 0;
	for (int i = 0; i < k; i++) {
		long long n, d, e;
		cin >> n >> d >> e;
		i128 ed = (i128)e * d;
		i128 m128 = (i128)n - ed + 2;
		bool ok = false;
		long long p = 0, q = 0;
		if (m128 >= 2 && m128 <= (i128)4e18) {
			long long m = (long long)m128;
			i128 D = (i128)m * m - (i128)4 * n;
			if (D >= 0) {
				long long s = isqrt128(D);
				if ((i128)s * s == D && ((m - s) % 2 == 0)) {
					long long pp = (m - s) / 2, qq = (m + s) / 2;
					if (pp >= 1 && (i128)pp * qq == (i128)n) {
						ok = true; p = pp; q = qq;
					}
				}
			}
		}
		if (ok) cout << p << ' ' << q << "\n";
		else cout << "NO\n";
	}
	return 0;
}
