// S054 Gift
// Gift g starts with student s_g and reaches its owner exactly
// when the net displacement d (left passes minus right passes)
// satisfies d = g - s_g (mod N). Let R be the set of required
// residues. A walk's visited set on Z is an interval [-a, b];
// residue r is covered iff b >= r or a >= N - r, and the cheapest
// walk visiting exactly that interval costs min(2a + b, a + 2b).
// For fixed a the cheapest feasible b only changes when a passes
// a threshold N - r, so evaluating a in {0} U {N - r : r in R}
// gives the optimum.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<int> holder(N + 1); // gift -> student holding it
	for (int i = 1; i <= N; i++) {
		int g;
		cin >> g;
		holder[g] = i;
	}
	vector<int> R;
	vector<char> seen(N, 0);
	for (int g = 1; g <= N; g++) {
		int r = (g - holder[g]) % N;
		if (r < 0) r += N;
		if (!seen[r]) { seen[r] = 1; R.push_back(r); }
	}
	sort(R.begin(), R.end());
	// candidate a values: 0 and N - r for r in R (r = 0 gives N, equivalent to 0 coverage-wise but costlier; harmless)
	vector<int> cand = {0};
	for (int r : R) cand.push_back(N - r);
	long long best = LLONG_MAX;
	for (int a : cand) {
		int b = 0;
		for (int r : R) {
			if (N - r > a) b = max(b, r); // not covered on the left: must be covered on the right
		}
		long long cost = min(2LL * a + b, (long long)a + 2LL * b);
		best = min(best, cost);
	}
	cout << best << "\n";
	return 0;
}
