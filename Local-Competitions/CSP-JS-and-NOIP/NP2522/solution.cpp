// NP2522 清倉甩賣 (sale)
// Count pricings w in {1,2}^n for which greedy-by-ratio
// (a_i/w_i desc, ties by a_i desc, then index) reaches the
// optimum subset value under the same pricing, mod 998244353.
//
// Characterisation (verified against brute force): greedy
// fails iff there is a "critical" item - a cost-2 item u
// considered when the spent amount is exactly m-1 - whose
// swap against the cheapest cost-1 item(s) taken improves
// the total. Failing pricings partition by their FIRST
// critical item u. Sort items by a desc (ties: index asc).
// For fixed u (0-based position p, alpha = p), let
// beta = #{i : 2 a_i > a_u} (the items preceding u in ratio
// order are exactly the cost-2 items before u in this order
// plus the cost-1 items in the first beta positions). Then u
// is first-critical iff t_A + o_B = m-1-alpha, where t_A is
// the number of cost-2 items before u and o_B the number of
// cost-1 items strictly between u and position beta.
// Writing l for the last cost-1 position <= beta (the
// cheapest cost-1 item greedy holds from that range), the
// assignments factorise: a binomial factor for the prefix
// (Vandermonde collapses the l-in-B sum to C(l-1, m-2-alpha))
// times a suffix factor for the first cost-1 item after
// beta (or none): G(v) = [v < a_u] + (2^{n-R0} - 1), with
// R0 = max(beta, first position with a < a_u - v).
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 998244353;
long long modpow(long long b, long long e) {
	long long r = 1;
	while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
	return r;
}
int main() {
	if (!freopen("sale.in", "r", stdin)) return 0;
	if (!freopen("sale.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int c, T;
	if (!(cin >> c >> T)) return 0;
	struct Case { int n, m; vector<long long> a; };
	vector<Case> cases(T);
	int maxN = 0;
	for (int tc = 0; tc < T; tc++) {
		cin >> cases[tc].n >> cases[tc].m;
		cases[tc].a.resize(cases[tc].n);
		for (int i = 0; i < cases[tc].n; i++) cin >> cases[tc].a[i];
		maxN = max(maxN, cases[tc].n);
	}
	vector<long long> fact(maxN + 1), ifact(maxN + 1), pow2(maxN + 2);
	fact[0] = 1;
	for (int i = 1; i <= maxN; i++) fact[i] = fact[i - 1] * i % MOD;
	ifact[maxN] = modpow(fact[maxN], MOD - 2);
	for (int i = maxN; i > 0; i--) ifact[i - 1] = ifact[i] * i % MOD;
	pow2[0] = 1;
	for (int i = 1; i <= maxN + 1; i++) pow2[i] = pow2[i - 1] * 2 % MOD;
	auto C = [&](int nn, int kk) -> long long {
		if (kk < 0 || kk > nn || nn < 0) return 0;
		return fact[nn] * ifact[kk] % MOD * ifact[nn - kk] % MOD;
	};
	for (auto& cs : cases) {
		int n = cs.n, m = cs.m;
		vector<int> ord(n);
		iota(ord.begin(), ord.end(), 0);
		sort(ord.begin(), ord.end(), [&](int x, int y) {
			if (cs.a[x] != cs.a[y]) return cs.a[x] > cs.a[y];
			return x < y;
		});
		vector<long long> a(n);
		for (int i = 0; i < n; i++) a[i] = cs.a[ord[i]];
		// first index with a[idx] < theta (a sorted desc)
		auto firstLess = [&](long long theta) {
			int lo = 0, hi = n;
			while (lo < hi) {
				int mid = (lo + hi) / 2;
				if (a[mid] < theta) hi = mid; else lo = mid + 1;
			}
			return lo;
		};
		long long failing = 0;
		for (int u = 0; u < n; u++) {
			int alpha = u;
			// beta = #{i : 2 a_i > a_u} = first index with 2 a_i <= a_u
			int lo = 0, hi = n;
			while (lo < hi) {
				int mid = (lo + hi) / 2;
				if (2 * a[mid] <= a[u]) hi = mid; else lo = mid + 1;
			}
			int beta = lo;
			auto G = [&](long long v) -> long long {
				long long g = (v < a[u]) ? 1 : 0;
				long long theta = a[u] - v;
				if (theta > 1) {
					int R0 = max(beta, firstLess(theta));
					if (R0 <= n - 1) g += pow2[n - R0] - 1;
				}
				return g % MOD;
			};
			for (int ell = 0; ell < alpha; ell++) {
				long long F = C(ell, m - 1 - 2 * alpha + ell + 1);
				if (F) failing = (failing + F * G(a[ell])) % MOD;
			}
			for (int ell = u + 1; ell < beta; ell++) {
				long long F = C(ell - 1, m - 2 - alpha);
				if (F) failing = (failing + F * G(a[ell])) % MOD;
			}
		}
		long long ans = (pow2[n] - failing) % MOD;
		if (ans < 0) ans += MOD;
		cout << ans << "\n";
	}
	return 0;
}
