// PL17L Let Me Count The Ways
// Valid fillings = standard Young tableaux of the two-row
// shape (N, M) (reverse the values). Hook-length formula:
// f = C(N+M, M) * (N-M+1) / (N+1)
//   = (N-M+1) * prod_{i=2..M} (N+i) / M!
// modulo p = 1,000,000,007 (prime), with 1 <= M <= N <= 1e9.
// If N + M >= p, Lucas's theorem gives C(N+M, M) = 0 mod p
// (M < p <= N+M < 2p and the low digit of M exceeds that of
// N+M because N < p), while N+1 is invertible, so f = 0.
// Otherwise all factors are < p and the products are taken
// directly with batched reduction.
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;
long long modpow(long long a, long long e) {
	long long r = 1;
	while (e) {
		if (e & 1) r = r * a % MOD;
		a = a * a % MOD;
		e >>= 1;
	}
	return r;
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long N, M;
	if (!(cin >> N >> M)) return 0;
	if (N + M >= MOD) {
		cout << 0 << "\n";
		return 0;
	}
	__int128 num = 1;
	long long numMod = 1;
	int batch = 0;
	for (long long i = 2; i <= M; i++) {
		num *= (N + i);
		if (++batch == 4) {
			numMod = (long long)(numMod * (long long)(num % MOD) % MOD);
			num = 1; batch = 0;
		}
	}
	if (batch) numMod = (long long)(numMod * (long long)(num % MOD) % MOD);
	__int128 den = 1;
	long long denMod = 1;
	batch = 0;
	for (long long i = 2; i <= M; i++) {
		den *= i;
		if (++batch == 4) {
			denMod = (long long)(denMod * (long long)(den % MOD) % MOD);
			den = 1; batch = 0;
		}
	}
	if (batch) denMod = (long long)(denMod * (long long)(den % MOD) % MOD);
	long long ans = (N - M + 1) % MOD * numMod % MOD * modpow(denMod, MOD - 2) % MOD;
	cout << ans << "\n";
	return 0;
}
