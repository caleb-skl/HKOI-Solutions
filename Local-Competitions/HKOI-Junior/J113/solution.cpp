// J113 Factor Factory: for each m <= N, rearrange the prime
// factors of m (with multiplicity) to form the largest number;
// output the largest value over all m. The number of digits of
// m's factorisation is at most floor(log2 N): a prime p
// contributes digits(p) digits at a multiplicative cost of p,
// and digits(p) <= log2(p) with equality only for p = 2. Writing
// L = floor(log2 N) and slack = log2 N - L < 1, a factorisation
// with L digits needs total "waste" sum(log2 p - digits(p)) <=
// slack; but waste(3) = 0.585 and every other prime except 2 has
// waste > 1, so the only L-digit multisets are all 2s, or one 3
// with L - 1 twos (feasible iff 3 * 2^(L-1) <= N). The largest
// arrangement is then "3" followed by twos, or all twos.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	unsigned long long N;
	if (!(cin >> N)) return 0;
	if (N < 2) {
		cout << 0 << "\n";
		return 0;
	}
	int L = 63 - __builtin_clzll(N); // floor(log2 N)
	__int128 withThree = (__int128)3 << (L - 1); // 3 * 2^(L-1), valid for L >= 1
	if (withThree <= N) {
		cout << '3' << string(L - 1, '2') << "\n";
	} else {
		cout << string(L, '2') << "\n";
	}
	return 0;
}
