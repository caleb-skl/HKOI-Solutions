// J172 Card Game: a permutation of 1..N whose longest increasing
// and longest decreasing subsequences have maximum exactly K.
// By Erdos-Szekeres this is possible iff K * K >= N. Construction:
// split 1..N into consecutive groups of size at most K and output
// each group in decreasing order. An increasing subsequence takes
// at most one element per group, so LIS = number of groups <= K;
// a decreasing subsequence lies inside one group, so LDS = largest
// group size <= K, and LDS = K whenever N > K (for N = K the single
// group gives the decreasing permutation, LIS = 1, LDS = N = K).
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long N, K;
	if (!(cin >> N >> K)) return 0;
	if (K * K < N) {
		cout << "Impossible\n";
		return 0;
	}
	bool first = true;
	for (long long start = 1; start <= N; start += K) {
		long long end = min(N, start + K - 1);
		for (long long v = end; v >= start; v--) {
			if (!first) cout << ' ';
			first = false;
			cout << v;
		}
	}
	cout << "\n";
	return 0;
}
