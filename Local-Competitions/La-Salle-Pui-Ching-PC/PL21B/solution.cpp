// PL21B - Boat Assignment
// Minimum number of boats so that every animal fits,
// boat capacities sorted descending and filled in that
// order. dp[mask] = (boats started, remaining capacity
// of the current boat), lexicographically minimal
// (fewer boats first, then more room left), over all
// ways to place exactly the animals of mask. Adding an
// animal either fits the current boat or starts the
// next one. O(2^N * N) for N <= 20.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	vector<long long> A(N);
	for (int i = 0; i < N; i++) cin >> A[i];
	vector<long long> X(M);
	for (int i = 0; i < M; i++) cin >> X[i];
	sort(X.begin(), X.end(), greater<long long>());
	for (int i = 0; i < N; i++) if (A[i] > X[0]) {
		cout << -1 << "\n";
		return 0;
	}
	int S = 1 << N;
	const int INF = 1e9;
	vector<int> boats(S, INF);
	vector<long long> rem(S, -1);
	boats[0] = 1;
	rem[0] = X[0];
	for (int mask = 0; mask < S; mask++) {
		if (boats[mask] == INF) continue;
		int b = boats[mask];
		long long r = rem[mask];
		for (int i = 0; i < N; i++) if (!(mask & (1 << i))) {
			int nmask = mask | (1 << i);
			int nb;
			long long nr;
			if (A[i] <= r) { nb = b; nr = r - A[i]; }
			else {
				if (b + 1 > M) continue;
				if (A[i] > X[b]) continue; // next boat is index b (0-based)
				nb = b + 1; nr = X[b] - A[i];
			}
			if (nb < boats[nmask] || (nb == boats[nmask] && nr > rem[nmask])) {
				boats[nmask] = nb;
				rem[nmask] = nr;
			}
		}
	}
	int ans = boats[S - 1];
	cout << (ans <= M ? ans : -1) << "\n";
	return 0;
}
