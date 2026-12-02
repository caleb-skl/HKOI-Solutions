// J093 Necklace: repaint the fewest beads so the sequence
// becomes invariant under some rotation by k (1 <= k <= N-1).
// Invariance under rotation by k forces equality exactly on the
// residue classes modulo d = gcd(N, k), so for each proper
// divisor d of N the cost is the sum over classes of
// (class size - largest colour frequency in the class); the
// answer is the minimum over all proper divisors.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	vector<int> b(N);
	for (int i = 0; i < N; i++) cin >> b[i];
	if (N == 1) {
		cout << 0 << "\n";
		return 0;
	}
	int ans = N;
	for (int d = 1; d < N; d++) {
		if (N % d != 0) continue;
		int cost = 0;
		for (int r = 0; r < d; r++) {
			unordered_map<int, int> freq;
			int sz = 0, mx = 0;
			for (int i = r; i < N; i += d) {
				mx = max(mx, ++freq[b[i]]);
				sz++;
			}
			cost += sz - mx;
		}
		ans = min(ans, cost);
	}
	cout << ans << "\n";
	return 0;
}
