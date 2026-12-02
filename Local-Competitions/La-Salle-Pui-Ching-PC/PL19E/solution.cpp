// PL19E - Eat More
// dp[i] = number of ways to partition the first i dishes,
// dp[0] = 1. With prefix sums P, dp[i] = sum of dp[j] over
// j < i with |P_i - P_j| <= K. Prefix sums are not monotone
// (A_i may be negative), so coordinate-compress all P values
// and keep a Fenwick tree of dp values keyed by P_j; each
// query is a range sum over [P_i - K, P_i + K] located by
// binary search in the sorted coordinate list.
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;

struct Fenwick {
	int n;
	vector<long long> bit;
	Fenwick(int n) : n(n), bit(n + 1, 0) {}
	void add(int idx, long long val) {
		for (int i = idx + 1; i <= n; i += i & -i) {
			bit[i] += val;
			if (bit[i] >= MOD) bit[i] -= MOD;
		}
	}
	long long sumPrefix(int idx) const { // sum of [0..idx]
		long long s = 0;
		for (int i = idx + 1; i > 0; i -= i & -i) {
			s += bit[i];
			if (s >= MOD) s -= MOD;
		}
		return s;
	}
	long long rangeSum(int l, int r) const {
		if (l > r) return 0;
		long long s = sumPrefix(r) - (l ? sumPrefix(l - 1) : 0);
		return (s % MOD + MOD) % MOD;
	}
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	long long K;
	if (!(cin >> N >> K)) return 0;
	vector<long long> P(N + 1, 0);
	for (int i = 1; i <= N; i++) {
		long long a; cin >> a;
		P[i] = P[i - 1] + a;
	}
	vector<long long> coords = P;
	sort(coords.begin(), coords.end());
	coords.erase(unique(coords.begin(), coords.end()), coords.end());
	Fenwick ft((int)coords.size());
	auto posOf = [&](long long v) {
		return (int)(lower_bound(coords.begin(), coords.end(), v) - coords.begin());
	};
	ft.add(posOf(P[0]), 1);
	long long dpi = 0;
	for (int i = 1; i <= N; i++) {
		long long lo = P[i] - K, hi = P[i] + K;
		int l = (int)(lower_bound(coords.begin(), coords.end(), lo) - coords.begin());
		int r = (int)(upper_bound(coords.begin(), coords.end(), hi) - coords.begin()) - 1;
		dpi = ft.rangeSum(l, r);
		ft.add(posOf(P[i]), dpi);
	}
	cout << dpi % MOD << "\n";
	return 0;
}
