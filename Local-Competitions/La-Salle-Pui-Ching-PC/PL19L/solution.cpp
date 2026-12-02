// PL19L - LRTB and TBRL
// The two readings coincide iff for every position t the
// cell at LRTB position t carries the same character as
// the cell at TBRL position t. LRTB position of (r, c)
// (0-based) is r * C + c; TBRL position is (C - 1 - c) * R
// + r. Union-find over these pairings gives the number of
// independent cell groups g; the answer is N^g mod 1e9+7.
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long N;
	int R, C;
	if (!(cin >> N >> R >> C)) return 0;
	int V = R * C;
	vector<int> parent(V);
	iota(parent.begin(), parent.end(), 0);
	function<int(int)> find = [&](int x) {
		while (parent[x] != x) {
			parent[x] = parent[parent[x]];
			x = parent[x];
		}
		return x;
	};
	for (int t = 0; t < V; t++) {
		// cell at TBRL position t: t = q * R + s, column
		// C - 1 - q, row s
		int q = t / R, s = t % R;
		int r = s, c = C - 1 - q;
		int other = r * C + c; // its LRTB index
		int ra = find(t), rb = find(other);
		if (ra != rb) parent[ra] = rb;
	}
	long long groups = 0;
	for (int i = 0; i < V; i++) if (find(i) == i) groups++;
	long long ans = 1, base = N % MOD;
	while (groups) {
		if (groups & 1) ans = ans * base % MOD;
		base = base * base % MOD;
		groups >>= 1;
	}
	cout << ans << "\n";
	return 0;
}
