// NP2503 異或和 (xor)
// Maximum number of pairwise-disjoint subarrays with XOR k.
// With prefix XORs P, subarray (l, r] has XOR P[r] ^ P[l].
// Greedy by earliest right end (interval scheduling): scan r
// from 1..n; if P[r] ^ k has occurred at some index in
// [lastEnd, r), take that interval and set lastEnd = r.
// latestPos[v] = the largest index < r with P[index] = v
// (values < 2^20, so a flat array works).
#include <bits/stdc++.h>
using namespace std;
int main() {
	if (!freopen("xor.in", "r", stdin)) return 0;
	if (!freopen("xor.out", "w", stdout)) return 0;
	int n;
	int k;
	if (!(cin >> n >> k)) return 0;
	const int SZ = 1 << 20;
	vector<int> latest(SZ, -1);
	int pref = 0;
	latest[0] = 0;
	int lastEnd = 0, ans = 0;
	for (int r = 1; r <= n; r++) {
		int a; cin >> a;
		pref ^= a;
		int need = pref ^ k;
		if (latest[need] >= lastEnd) {
			ans++;
			lastEnd = r;
		}
		latest[pref] = r;
	}
	cout << ans << "\n";
	return 0;
}
