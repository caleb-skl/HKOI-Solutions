// PL19F - Find the Base
// For each base x in [2, B], count how many A_i have base-x
// digit sum exactly M; report the bases attaining the max.
// Bases x <= 316: digit sums of every v <= 10^5 by the DP
// ds(v) = ds(v / x) + v % x in increasing v.
// Bases x >= 317: v < x^2, so v has at most two digits
// v = a*x + b with digit sum a + b. For a + b = M this gives
// v = a*(x-1) + M; enumerate (a, t = x-1) pairs with
// 1 <= a <= M, a <= t, M - a <= t. Single-digit values
// (v < x) have digit sum v, so v = M contributes freq[M]
// to every base x > M (range add).
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, B;
	long long M;
	if (!(cin >> N >> M >> B)) return 0;
	const int VMAX = 100000;
	vector<int> freq(VMAX + 1, 0);
	int amax = 0;
	for (int i = 0; i < N; i++) {
		int a; cin >> a;
		freq[a]++;
		amax = max(amax, a);
	}
	vector<int> cnt(B + 1, 0);
	const int SMALL = 316;
	int smallLim = min(B, SMALL);
	vector<int> ds(amax + 1, 0);
	for (int x = 2; x <= smallLim; x++) {
		ds[0] = 0;
		long long c = 0;
		for (int v = 1; v <= amax; v++) {
			ds[v] = ds[v / x] + v % x;
			if (ds[v] == M) c += freq[v];
		}
		cnt[x] = (int)c;
	}
	if (B > SMALL) {
		// two-digit contributions for bases x >= SMALL + 1
		for (long long a = 1; a <= M; a++) {
			long long b = M - a;
			// t = x - 1 ranges over [max(SMALL, a, b), B - 1]
			// with v = a * t + M <= amax.
			long long tlo = max<long long>({SMALL, a, b});
			long long thi = min<long long>(B - 1, (amax - M) / a);
			for (long long t = tlo; t <= thi; t++) {
				long long v = a * t + M;
				if (v >= 1 && v <= amax) cnt[t + 1] += freq[v];
			}
		}
		// single-digit: v = M in every base x > M
		if (M <= amax && freq[M] > 0) {
			long long lo = max<long long>(SMALL + 1, M + 1);
			for (long long x = lo; x <= B; x++) cnt[x] += freq[M];
		}
	}
	int best = 0;
	for (int x = 2; x <= B; x++) best = max(best, cnt[x]);
	vector<int> ans;
	for (int x = 2; x <= B; x++) if (cnt[x] == best) ans.push_back(x);
	cout << ans.size() << "\n";
	for (size_t i = 0; i < ans.size(); i++) {
		if (i) cout << ' ';
		cout << ans[i];
	}
	if (!ans.empty()) cout << "\n";
	return 0;
}
