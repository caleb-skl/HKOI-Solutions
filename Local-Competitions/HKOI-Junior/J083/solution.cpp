// J083 Count 1s: total number of 1 bits in the binary
// representations of 1..N (N up to 2^58). For each bit, count
// complete cycles of length 2^(b+1) (each contributes 2^b ones)
// plus the partial cycle remainder.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long N;
	if (!(cin >> N)) return 0;
	__int128 ans = 0;
	long long n = N + 1; // count over 0..N; 0 contributes nothing
	for (int b = 0; b < 60; b++) {
		__int128 cycle = (__int128)1 << (b + 1);
		__int128 full = n / cycle;
		ans += full * ((__int128)1 << b);
		__int128 rem = n % cycle - ((__int128)1 << b);
		if (rem > 0) ans += rem;
		if (( (__int128)1 << b) > (__int128)N && full == 0) {
			// still need higher bits only if N has them
			if (b > 60) break;
		}
	}
	long long out = (long long)ans; // fits: max ~58 * 2^57 < 2^63
	cout << out << "\n";
	return 0;
}
