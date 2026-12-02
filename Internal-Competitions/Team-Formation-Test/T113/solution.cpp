// T113 Stones Rearrangement (interactive)
// The judge answers each guessed permutation with its Kendall-tau
// distance to the hidden permutation pi. For k = 1..N-1 let g_k be the
// identity with element k moved to the end. Only pairs (k, y) with
// y > k change, so d(g_k) = d0 + (N - k) - 2*b_k, where d0 is the
// inversion count of pi and b_k = #{y > k : y before k in pi}.
// Summing over k and using sum b_k = d0 (as b_N = 0) gives
// d0 = (sum_k d(g_k) - N(N-1)/2) / (N - 3) for N > 3, hence every b_k.
// pi is then rebuilt by inserting k = N, N-1, ..., 1 at position b_k
// among the already-placed larger elements. Total guesses: N.
// For N <= 3 the direct method (identity probe, per-element probes,
// final guess) is used; its budget is ample.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	auto guess = [&](const vector<int> &p) -> long long {
		for (int i = 0; i < N; i++) {
			if (i) cout << ' ';
			cout << p[i];
		}
		cout << '\n' << flush;
		long long A;
		cin >> A;
		return A;
	};
	vector<int> ident(N);
	iota(ident.begin(), ident.end(), 1);
	if (N <= 3) {
		long long A = guess(ident);
		if (A == 0) return 0;
		// brute force over all permutations using distance answers
		vector<int> perm = ident;
		do {
			if (perm == ident) continue;
			if (guess(perm) == 0) return 0;
		} while (next_permutation(perm.begin(), perm.end()));
		return 0;
	}
	vector<long long> dk(N, 0); // 1-based k
	for (int k = 1; k <= N - 1; k++) {
		vector<int> g;
		g.reserve(N);
		for (int v = 1; v <= N; v++) if (v != k) g.push_back(v);
		g.push_back(k);
		long long A = guess(g);
		if (A == 0) return 0;
		dk[k] = A;
	}
	long long sum = 0;
	for (int k = 1; k <= N - 1; k++) sum += dk[k];
	long long d0 = (sum - (long long)N * (N - 1) / 2) / (N - 3);
	vector<int> pi;
	for (int k = N; k >= 1; k--) {
		long long bk = (k == N) ? 0 : ((N - k) + d0 - dk[k]) / 2;
		pi.insert(pi.begin() + (size_t)bk, k);
	}
	guess(pi);
	return 0;
}
