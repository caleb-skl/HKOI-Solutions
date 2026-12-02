// T012 Stamp: the final visible stamps must total exactly M using the
// minimum possible number of stamps K (unbounded coin change over the
// given denominations). Old stamps can be kept only as part of such a
// minimum representation: a subset S of old stamps is keepable iff
// f[M - sum(S)] + |S| == K, where f[x] is the minimum number of stamps
// summing to x. Maximise |S| by subset-sum DP over the old stamps;
// the answer is K - max|S|.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	const int DEN[] = {1, 2, 3, 4, 8, 10, 13, 20, 25, 31, 40, 50, 100, 200, 240, 480, 500};
	int M;
	if (!(cin >> M)) return 0;
	int N;
	cin >> N;
	vector<int> oldStamps(N);
	for (int i = 0; i < N; i++) cin >> oldStamps[i];
	const int INF = 1e9;
	vector<int> f(M + 1, INF);
	f[0] = 0;
	for (int x = 1; x <= M; x++)
		for (int d : DEN) if (d <= x) f[x] = min(f[x], f[x - d] + 1);
	int K = f[M];
	// subset-sum over old stamps that are valid denominations:
	// h[s] = max number of old stamps in a subset summing to s
	set<int> denSet(begin(DEN), end(DEN));
	vector<int> vals;
	for (int v : oldStamps) if (denSet.count(v)) vals.push_back(v);
	int sumAll = accumulate(vals.begin(), vals.end(), 0);
	// h[s] = bitmask of achievable subset sizes for sum s (the keepability
	// condition involves |S| exactly, so all sizes must be tracked)
	vector<unsigned> h(sumAll + 1, 0);
	h[0] = 1u; // size 0
	for (int v : vals) {
		for (int s = sumAll - v; s >= 0; s--) {
			if (h[s]) h[s + v] |= (h[s] << 1);
		}
	}
	int best = 0;
	for (int s = 0; s <= sumAll && s <= M; s++) {
		if (!h[s]) continue;
		for (int sz = 0; sz <= (int)vals.size(); sz++) {
			if ((h[s] >> sz) & 1u) {
				if (f[M - s] + sz == K) best = max(best, sz);
			}
		}
	}
	cout << (K - best) << "\n";
	return 0;
}
