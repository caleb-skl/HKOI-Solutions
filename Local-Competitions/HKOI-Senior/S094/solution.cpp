// S094 Reaching the Destination
// The position never decreases: from i <= N-1 with roll k <= 2 the
// bounce 2N-i-k only occurs at i = N-1, k = 2, and stays at N-1.
// So from start P, follow partial sums of A: the first index t where
// the sum reaches >= N-1 decides - sum == N finishes at t; sum ==
// N-1 finishes at the next roll equal to 1 after t (rolls of 0 and 2
// keep the position at N-1). Two pointers over the prefix sums give
// every P's t in O(M); the positions of 1s are scanned with a second
// pointer. Minimise Q = finish - P + 1, ties to the smaller P.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	vector<int> pref(M + 1, 0);
	vector<int> ones;
	ones.reserve(M);
	for (int i = 1; i <= M; i++) {
		int a;
		cin >> a;
		pref[i] = pref[i - 1] + a;
		if (a == 1) ones.push_back(i);
	}
	long long bestQ = LLONG_MAX;
	int bestP = -1;
	int t = 0;
	size_t oi = 0;
	for (int P = 1; P <= M; P++) {
		if (t < P - 1) t = P - 1;
		long long target = (long long)pref[P - 1] + N - 1;
		while (t < M && pref[t] < target) t++;
		if (pref[t] < target) break; // targets are nondecreasing in P
		long long sum = (long long)pref[t] - pref[P - 1];
		long long finish = -1;
		if (sum == N) {
			finish = t;
		} else { // sum == N-1: wait for the next 1 after t
			while (oi < ones.size() && ones[oi] <= t) oi++;
			// note: oi is nondecreasing as t grows with P
			if (oi < ones.size()) finish = ones[oi];
		}
		if (finish != -1) {
			long long Q = finish - P + 1;
			if (Q < bestQ) { bestQ = Q; bestP = P; }
		}
	}
	if (bestP == -1) cout << "Impossible\n";
	else cout << bestP << ' ' << bestQ << "\n";
	return 0;
}
