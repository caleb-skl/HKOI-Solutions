// S061 Three Little Pigs
// Choose a from A, b from B, c from C maximising a + b + c <= N.
// Sort B ascending and C ascending; for each a, sweep b ascending
// while a pointer on C descends - the best pair (b, c) for the
// remaining budget is found in O(M), giving O(M^2) overall.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long N;
	int M;
	if (!(cin >> N >> M)) return 0;
	vector<long long> A(M), B(M), C(M);
	for (auto &x : A) cin >> x;
	for (auto &x : B) cin >> x;
	for (auto &x : C) cin >> x;
	sort(B.begin(), B.end());
	sort(C.begin(), C.end());
	long long best = -1, ba = 0, bb = 0, bc = 0;
	for (long long a : A) {
		long long rem = N - a;
		int j = M - 1;
		for (int i = 0; i < M; i++) {
			if (B[i] > rem) break;
			while (j >= 0 && B[i] + C[j] > rem) j--;
			if (j < 0) break;
			long long sum = a + B[i] + C[j];
			if (sum > best) { best = sum; ba = a; bb = B[i]; bc = C[j]; }
		}
	}
	cout << ba << ' ' << bb << ' ' << bc << "\n";
	return 0;
}
