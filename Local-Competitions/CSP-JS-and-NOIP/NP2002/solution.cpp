// NP2002 - Live Award
// Scores are in [0, 600]. Maintain a Fenwick tree of score
// frequencies; after the p-th score, the planned number of
// winners is k = max(1, p * w / 100) (integer arithmetic),
// and the cut-off is the k-th largest score seen so far.
#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
	int n;
	vector<int> bit;
	Fenwick(int n = 0): n(n), bit(n + 1, 0) {}
	void add(int idx, int delta) {
		for (int i = idx + 1; i <= n; i += i & (-i)) bit[i] += delta;
	}
	int sumPrefix(int idx) const {
		int s = 0;
		for (int i = idx + 1; i > 0; i -= i & (-i)) s += bit[i];
		return s;
	}
	// smallest score s such that #(scores <= s) >= k (k >= 1)
	int kth(int k) const {
		int idx = 0;
		int mask = 1;
		while ((mask << 1) <= n) mask <<= 1;
		for (int step = mask; step; step >>= 1) {
			int nxt = idx + step;
			if (nxt <= n && bit[nxt] < k) {
				k -= bit[nxt];
				idx = nxt;
			}
		}
		return idx; // 0-based score = idx (since tree index = score + 1)
	}
};

int main() {
	if (!freopen("live.in", "r", stdin)) return 0;
	if (!freopen("live.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, w;
	if (!(cin >> n >> w)) return 0;
	Fenwick fw(601);
	for (int p = 1; p <= n; p++) {
		int s;
		cin >> s;
		fw.add(s, 1);
		int k = max(1, (int)((long long)p * w / 100));
		// k-th largest = (p - k + 1)-th smallest
		int cutoff = fw.kth(p - k + 1);
		if (p > 1) cout << ' ';
		cout << cutoff;
	}
	cout << '\n';
	return 0;
}
