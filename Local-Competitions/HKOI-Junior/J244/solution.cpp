// J244 Passing Rate: maximise the number of students at or above the
// class average after each score moves by at most D. The passers can
// be taken as the k highest scores (exchange argument). For fixed k,
// the top-k all pass iff the average can be kept at or below the
// weakest passer's value: with floor m for the passers the total is
// minimised at sum_P max(lo, m) + sum_Q lo, the condition N*m >= that
// minimum is monotone in m, and it suffices to check m* = min_P hi.
// Feasibility is monotone in k, so binary search; prefix sums make
// each check O(log N).
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	int64 D;
	if (!(cin >> N >> D)) return 0;
	vector<int64> A(N);
	for (int i = 0; i < N; i++) cin >> A[i];
	sort(A.begin(), A.end());
	vector<int64> lo(N), hi(N), preLo(N + 1, 0), preHi(N + 1, 0);
	for (int i = 0; i < N; i++) {
		lo[i] = A[i] - D;
		hi[i] = A[i] + D;
		preLo[i + 1] = preLo[i] + lo[i];
		preHi[i + 1] = preHi[i] + hi[i];
	}
	auto rangeSum = [&](const vector<int64>& pre, int l, int r) -> int64 { // [l, r)
		return pre[r] - pre[l];
	};
	// sum of max(lo_j, floor) over j in [l, r): lo is nondecreasing
	auto sumMaxLo = [&](int l, int r, int64 floor) -> int64 {
		int split = lower_bound(lo.begin() + l, lo.begin() + r, floor) - lo.begin();
		return floor * (split - l) + rangeSum(preLo, split, r);
	};
	// Feasibility of "all top-k students pass": with m the weakest
	// passer's floor, the total is minimised by setting passers to
	// max(lo, m) and everyone else to lo; the condition N*m >= that
	// minimum is monotone in m, so check at m* = min hi over the
	// passers. (Other students are unconstrained: they may pass too.)
	auto feasible = [&](int k) -> bool {
		if (k == 0) return true;
		int q = N - k; // Q = [0, q), P = [q, N)
		int64 mstar = hi[q];
		int64 sumPlo = sumMaxLo(q, N, mstar);
		int64 sumQlo = rangeSum(preLo, 0, q);
		return (int64)N * mstar >= sumPlo + sumQlo;
	};
	int loK = 0, hiK = N;
	while (loK < hiK) {
		int mid = loK + (hiK - loK + 1) / 2;
		if (feasible(mid)) loK = mid; else hiK = mid - 1;
	}
	cout << loK << "\n";
	return 0;
}
