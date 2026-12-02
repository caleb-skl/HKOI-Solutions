// NP2123 - Variance
// The operation a_i <- a_{i-1} + a_{i+1} - a_i swaps the
// adjacent differences d_{i-1} and d_i, so the reachable
// sequences are exactly the permutations of the difference
// multiset, with a_1 fixed. The minimum is attained by a
// "valley" arrangement: inserting the differences in
// ascending order, each at either end of the sequence built
// so far. DP over the placed prefix: state j = sum of the
// prefix sums P of the partial sequence, value f = sum of
// P^2 (both for the partial sequence starting at 0).
// Appending difference x (new total S): j += S, f += S^2.
// Prepending x as the (k)-th difference: j += k*x,
// f += k*x^2 + 2*j*x. The answer is min_j n*f - j^2.
#include <bits/stdc++.h>
using namespace std;

int main() {
	if (!freopen("variance.in", "r", stdin)) return 0;
	if (!freopen("variance.out", "w", stdout)) return 0;
	int n;
	if (!(cin >> n)) return 0;
	vector<long long> a(n);
	for (auto& x : a) cin >> x;
	if (n <= 1) {
		cout << 0 << "\n";
		return 0;
	}
	int m = n - 1;
	vector<long long> b(m);
	for (int i = 0; i < m; i++) b[i] = a[i + 1] - a[i];
	sort(b.begin(), b.end());
	vector<long long> s(m + 1, 0);
	for (int i = 0; i < m; i++) s[i + 1] = s[i] + b[i];
	const long long INF = (long long)4e18;
	// k = 1 (0-indexed difference 0)
	vector<long long> f(1 + (size_t)(s[1] * 1), INF), nf;
	f[(size_t)b[0]] = b[0] * b[0];
	long long curMax = s[1] * 1;
	for (int k = 2; k <= m; k++) {
		long long x = b[k - 1];
		long long newMax = s[k] * k;
		nf.assign((size_t)newMax + 1, INF);
		for (long long j = 0; j <= curMax; j++) {
			long long fj = f[(size_t)j];
			if (fj == INF) continue;
			// prepend
			long long nj = j + x * k;
			long long nv = fj + (long long)k * x * x + 2 * j * x;
			if (nv < nf[(size_t)nj]) nf[(size_t)nj] = nv;
			// append
			nj = j + s[k];
			nv = fj + s[k] * s[k];
			if (nv < nf[(size_t)nj]) nf[(size_t)nj] = nv;
		}
		f.swap(nf);
		curMax = newMax;
	}
	long long ans = INF;
	for (long long j = 0; j <= curMax; j++) {
		if (f[(size_t)j] == INF) continue;
		ans = min(ans, (long long)n * f[(size_t)j] - j * j);
	}
	cout << ans << "\n";
	return 0;
}
