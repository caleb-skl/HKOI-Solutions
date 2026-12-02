// G264 Infinite Whack-A-Mole
// Let w[i] be the number of whacks in hole i. Hole i receives
// 2 w[i-1] moles, so w[1] <= 1 and w[i] <= 2 w[i-1]; hole N
// ends with 2 w[N-1] - w[N] moles, and Alice wins the moment
// that count first equals M, so minimise sum w[i] subject to
// 2 w[N-1] - w[N] = M. For a fixed a = w[N-1], the cheapest
// upstream chain is forced backwards: w[i] = ceil(w[i+1] / 2).
// The total S(a) + (2a - M) is nondecreasing in a, hence the
// optimum is a = ceil(M/2), w[N] = 2a - M, feasible iff the
// chain reaches w[1] <= 1, i.e. iff a <= 2^(N-2). For N = 1
// hole 1 simply starts with 1 mole: answer 0 iff M = 1.
#include <bits/stdc++.h>
using namespace std;
static string toStr(__int128 x) {
	if (x == 0) return "0";
	string s;
	while (x > 0) { s.push_back('0' + (int)(x % 10)); x /= 10; }
	reverse(s.begin(), s.end());
	return s;
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long N, M;
	if (!(cin >> N >> M)) return 0;
	if (N == 1) {
		cout << (M == 1 ? 0 : -1) << "\n";
		return 0;
	}
	__int128 a = (M + 1) / 2;          // ceil(M / 2)
	__int128 b = 2 * a - M;            // whacks in hole N
	// feasibility: a <= 2^(N-2) (only binding for small N)
	if (N - 2 < 63) {
		__int128 cap = (__int128)1 << (N - 2);
		if (a > cap) { cout << -1 << "\n"; return 0; }
	}
	// chain sum: N-1 terms v, ceil(v/2), ceil(v/4), ... (stays 1)
	__int128 sum = 0;
	__int128 v = a;
	__int128 terms = N - 1;
	while (terms > 0 && v > 1) {
		sum += v;
		v = (v + 1) / 2;
		terms--;
	}
	sum += terms; // every remaining term is 1
	cout << toStr(sum + b) << "\n";
	return 0;
}
