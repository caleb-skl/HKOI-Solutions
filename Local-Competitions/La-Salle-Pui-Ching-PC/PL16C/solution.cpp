// PL16C Annoying Mathematics
// Choose N distinct integers in [1, R] with LCM exactly K.
// Every chosen integer must divide K. For each prime power
// q = p^e exactly dividing K, some chosen integer must be a
// multiple of q, hence q <= R is necessary. A chosen integer
// can cover several prime powers at once; covering all of
// them with the fewest divisors of K bounded by R is a bin
// packing of the prime powers (K <= 1e9 has at most 9
// distinct prime factors), solved exactly by subset DP.
// Afterwards pad with arbitrary unused divisors of K (<= R);
// feasible iff the minimum cover size is <= N and the number
// of divisors of K not exceeding R is >= N.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long N, R, K;
	if (!(cin >> N >> R >> K)) return 0;
	// factor K, collect prime powers
	long long tmp = K;
	vector<long long> pp;
	for (long long p = 2; p * p <= tmp; p += (p == 2 ? 1 : 2)) {
		if (tmp % p == 0) {
			long long q = 1;
			while (tmp % p == 0) { tmp /= p; q *= p; }
			pp.push_back(q);
		}
	}
	if (tmp > 1) pp.push_back(tmp);
	int s = pp.size();
	for (long long q : pp) if (q > R) { cout << -1 << "\n"; return 0; }
	// all divisors of K that are <= R
	vector<long long> divs = {1};
	tmp = K;
	vector<pair<long long, int>> fac;
	for (long long p = 2; p * p <= tmp; p += (p == 2 ? 1 : 2)) {
		if (tmp % p == 0) {
			int e = 0;
			while (tmp % p == 0) { tmp /= p; e++; }
			fac.push_back({p, e});
		}
	}
	if (tmp > 1) fac.push_back({tmp, 1});
	for (auto &pr : fac) {
		int sz = divs.size();
		long long mul = 1;
		for (int e = 1; e <= pr.second; e++) {
			mul *= pr.first;
			for (int i = 0; i < sz; i++) {
				long long d = divs[i] * mul;
				if (d <= R) divs.push_back(d);
			}
		}
	}
	sort(divs.begin(), divs.end());
	divs.erase(unique(divs.begin(), divs.end()), divs.end());
	if ((long long)divs.size() < N) { cout << -1 << "\n"; return 0; }
	// subset products of prime powers (the divisor covering exactly that subset)
	int SZ = 1 << s;
	vector<long long> prod(SZ, 1);
	for (int mask = 1; mask < SZ; mask++) {
		int b = __builtin_ctz(mask);
		prod[mask] = prod[mask ^ (1 << b)] * pp[b];
	}
	const int INF = 1e9;
	vector<int> dp(SZ, INF);
	dp[0] = 0;
	vector<int> choice(SZ, -1);
	for (int mask = 1; mask < SZ; mask++) {
		// try every submask that fits in one divisor
		for (int sub = mask; sub; sub = (sub - 1) & mask) {
			if (prod[sub] <= R && dp[mask ^ sub] + 1 < dp[mask]) {
				dp[mask] = dp[mask ^ sub] + 1;
				choice[mask] = sub;
			}
		}
	}
	int full = SZ - 1;
	if (dp[full] > N) { cout << -1 << "\n"; return 0; }
	vector<long long> ans;
	{
		int mask = full;
		while (mask) {
			int sub = choice[mask];
			ans.push_back(prod[sub]);
			mask ^= sub;
		}
	}
	sort(ans.begin(), ans.end());
	ans.erase(unique(ans.begin(), ans.end()), ans.end());
	// pad with arbitrary unused divisors
	{
		unordered_set<long long> used(ans.begin(), ans.end());
		for (long long d : divs) {
			if ((long long)ans.size() >= N) break;
			if (!used.count(d)) { ans.push_back(d); used.insert(d); }
		}
	}
	if ((long long)ans.size() < N) { cout << -1 << "\n"; return 0; }
	for (long long i = 0; i < N; i++) {
		if (i) cout << ' ';
		cout << ans[(size_t)i];
	}
	cout << "\n";
	return 0;
}
