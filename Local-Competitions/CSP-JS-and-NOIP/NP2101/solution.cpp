// NP2101 - Distributing Candies (candy)
// The reward for taking k candies is k mod n; maximise
// over L <= k <= R. The residues increase by 1 per step,
// so the maximum is n - 1 iff the interval reaches a
// number congruent to n - 1 (mod n), i.e. iff
// (L mod n) + (R - L) >= n - 1; otherwise it is
// (L mod n) + (R - L).
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!freopen("candy.in", "r", stdin)) return 0;
	freopen("candy.out", "w", stdout);
	long long n, L, R;
	if (!(cin >> n >> L >> R)) return 0;
	long long r0 = L % n;
	long long len = R - L;
	long long ans = (r0 + len >= n - 1) ? (n - 1) : (r0 + len);
	cout << ans << "\n";
	return 0;
}
