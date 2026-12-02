// G254 Pyramidal Sequence
// The N-pyramidal sequence rises 1, 2, ..., N and falls back
// to 2, then repeats: its period is P = 2N - 2 (the endpoints
// 1 and N occur once per period - e.g. for N = 4 the page
// prints 1, 2, 3, 4, 3, 2, 1, 2, 3, ...). Within a period,
// value v sits at 0-based offsets v - 1 and 2N - 1 - v (the
// second coincides with the first for v = N and falls outside
// the period for v = 1). Greedy matching is optimal for
// subsequence embedding: keep the index of the last matched
// position and jump each next A_i to its earliest occurrence
// after it, O(1) per element via the two offsets.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long N;
	int M;
	if (!(cin >> N >> M)) return 0;
	vector<long long> A(M);
	for (int i = 0; i < M; i++) cin >> A[i];
	if (N == 1) { // S is all 1s, and every A_i = 1
		cout << M << "\n";
		return 0;
	}
	long long P = 2 * N - 2;
	long long pos = -1; // 0-based index of last match
	for (int i = 0; i < M; i++) {
		long long v = A[i];
		long long best = LLONG_MAX;
		long long offs[2] = {v - 1, 2 * N - 1 - v};
		for (int t = 0; t < 2; t++) {
			long long o = offs[t];
			if (o < 0 || o >= P) continue;
			if (t == 1 && o == offs[0]) continue;
			long long nxt = pos + 1;
			long long d = (o - nxt % P + P) % P;
			best = min(best, nxt + d);
		}
		pos = best;
	}
	cout << pos + 1 << "\n";
	return 0;
}
