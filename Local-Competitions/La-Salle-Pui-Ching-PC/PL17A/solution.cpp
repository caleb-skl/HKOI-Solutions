// PL17A Ambiguous Dates
// After permuting, month i has length L[i]; a date (d, m) is
// ambiguous iff d != m, d <= L[m] and m <= L[d] (only d, m <= M
// matter, so lengths are capped at M). Sorting L ascending is
// optimal: swapping an inversion L[i] > L[j] (i < j) never
// turns a pair on - for pairs (j, m) newly enabled by the swap,
// (i, m) was already enabled since L[m] >= j implies L[m] >= i;
// the pair (i, j) itself can only turn off because L[j] >= j
// and L[i] >= i would already have given L[j] >= i, L[i] >= j.
// With L ascending, for each m the partners d < m need
// L[d] >= m, i.e. d >= t_m (first index with L >= m), and
// d <= min(m - 1, L[m]); summing and doubling (the condition
// is symmetric in d, m) gives the count.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int M;
	if (!(cin >> M)) return 0;
	vector<long long> L(M + 1);
	for (int i = 1; i <= M; i++) {
		long long d; cin >> d;
		L[i] = min(d, (long long)M);
	}
	sort(L.begin() + 1, L.end());
	long long ans = 0;
	int t = 1;
	for (int m = 1; m <= M; m++) {
		while (t <= M && L[t] < m) t++;
		long long hi = min((long long)m - 1, L[m]);
		if (t <= hi) ans += hi - t + 1;
	}
	cout << ans * 2 << "\n";
	return 0;
}
