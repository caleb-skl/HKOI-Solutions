// NP2504 多邊形 (polygon)
// Count subsets of at least 3 sticks that form a polygon
// (sum > 2 * max). The statement gives NO modulo, and the
// count can be as large as 2^5000 (e.g. all sticks of length
// 1), so the counting is done in exact arbitrary precision
// (base 2^32 limbs).
//
// Sort the sticks. For a stick as the designated maximum
// (ties broken by index), the valid partners are exactly the
// subsets of earlier sticks whose sum exceeds it (a single
// earlier stick sums to at most the maximum itself, so the
// "at least 2 partners" condition is automatic). Subset-sum
// counts of the earlier sticks are kept capped at maxA in
// dp[] (sums above maxA are equivalent for every query), with
// dp[maxA + 1] the overflow bucket. Sticks are queried in
// groups of equal value v with count c: the j-th stick of the
// group (j earlier sticks of the same value) contributes
//   C(j,0) * S + C(j,1) * (T - 1) + (2^j - 1 - j) * T,
// where S = #subsets of earlier groups with sum > v and
// T = 2^(number of earlier sticks): subsets using t >= 1 of
// the earlier same-value sticks need the earlier-groups part
// to sum to more than v - t*v, which for t = 1 means
// "nonempty" and for t >= 2 is automatic. After querying, the
// group's sticks are folded into dp one at a time.
#include <bits/stdc++.h>
using namespace std;
struct Big {
	vector<uint32_t> d; // base 2^32, little-endian; empty = 0
	void trim() { while (!d.empty() && d.back() == 0) d.pop_back(); }
	bool isZero() const { return d.empty(); }
	void add(const Big &o) {
		uint64_t carry = 0;
		if (d.size() < o.d.size()) d.resize(o.d.size(), 0);
		for (size_t i = 0; i < d.size(); i++) {
			uint64_t cur = (uint64_t)d[i] + (i < o.d.size() ? o.d[i] : 0) + carry;
			d[i] = uint32_t(cur);
			carry = cur >> 32;
		}
		if (carry) d.push_back(uint32_t(carry));
	}
	void sub(const Big &o) { // *this >= o
		uint64_t borrow = 0;
		for (size_t i = 0; i < d.size(); i++) {
			uint64_t cur = (uint64_t)d[i] - (i < o.d.size() ? o.d[i] : 0) - borrow;
			d[i] = uint32_t(cur);
			borrow = (cur >> 63) & 1; // wrapped negative
		}
		trim();
	}
	void mulSmall(uint64_t m) {
		if (m == 0) { d.clear(); return; }
		uint64_t carry = 0;
		for (size_t i = 0; i < d.size(); i++) {
			__uint128_t cur = (__uint128_t)d[i] * m + carry;
			d[i] = uint32_t(cur);
			carry = uint64_t(cur >> 32);
		}
		while (carry) { d.push_back(uint32_t(carry)); carry >>= 32; }
	}
	static Big mul(const Big &A, const Big &B) {
		Big res;
		if (A.isZero() || B.isZero()) return res;
		res.d.assign(A.d.size() + B.d.size(), 0);
		for (size_t x = 0; x < A.d.size(); x++) {
			__uint128_t carry = 0;
			for (size_t y = 0; y < B.d.size(); y++) {
				__uint128_t cur = (__uint128_t)res.d[x + y] + (__uint128_t)A.d[x] * B.d[y] + carry;
				res.d[x + y] = uint32_t(cur);
				carry = cur >> 32;
			}
			size_t z = x + B.d.size();
			while (carry) {
				__uint128_t cur = (__uint128_t)res.d[z] + carry;
				res.d[z] = uint32_t(cur);
				carry = cur >> 32;
				z++;
			}
		}
		res.trim();
		return res;
	}
	string str() const {
		if (d.empty()) return "0";
		vector<uint32_t> t = d;
		string out;
		while (!t.empty()) {
			uint64_t rem = 0;
			for (int i = (int)t.size() - 1; i >= 0; i--) {
				uint64_t cur = (rem << 32) | t[i];
				t[i] = uint32_t(cur / 1000000000ULL);
				rem = cur % 1000000000ULL;
			}
			while (!t.empty() && t.back() == 0) t.pop_back();
			char buf[16];
			snprintf(buf, sizeof(buf), "%09llu", (unsigned long long)rem);
			out = string(buf) + out;
		}
		// strip leading zeros of the most significant chunk
		size_t p = out.find_first_not_of('0');
		return p == string::npos ? "0" : out.substr(p);
	}
};
static Big bigOne() { Big b; b.d = {1}; return b; }
int main() {
	if (!freopen("polygon.in", "r", stdin)) return 0;
	if (!freopen("polygon.out", "w", stdout)) return 0;
	int n;
	if (!(cin >> n)) return 0;
	vector<int> a(n);
	int maxA = 0;
	for (int i = 0; i < n; i++) { cin >> a[i]; maxA = max(maxA, a[i]); }
	sort(a.begin(), a.end());
	int SZ = maxA + 2; // 0..maxA exact sums, maxA+1 = overflow
	int OV = maxA + 1;
	vector<Big> dp(SZ);
	dp[0] = bigOne();
	Big total = bigOne(); // 2^(sticks processed)
	Big ans;
	long long curMax = 0; // largest exact sum reachable so far (capped)
	int i = 0;
	while (i < n) {
		int j = i;
		while (j < n && a[j] == a[i]) j++;
		int v = a[i], c = j - i;
		Big S; // subsets of earlier groups with sum > v
		for (int s = v + 1; s < SZ; s++) S.add(dp[s]);
		Big totalMinus1 = total; totalMinus1.sub(bigOne());
		Big pow2 = bigOne(); // 2^jj
		for (int jj = 0; jj < c; jj++) {
			Big contrib = S;
			if (jj >= 1) {
				Big t1 = totalMinus1; t1.mulSmall((uint64_t)jj);
				contrib.add(t1);
				Big coef = pow2; coef.sub(bigOne());
				Big jjB; jjB.d = {(uint32_t)jj}; coef.sub(jjB);
				Big t2 = Big::mul(total, coef);
				contrib.add(t2);
			}
			ans.add(contrib);
			pow2.mulSmall(2);
		}
		// fold the group's sticks into dp one at a time
		for (int t = 0; t < c; t++) {
			Big crossing;
			for (long long s = maxA - v + 1; s <= curMax && s <= maxA; s++) crossing.add(dp[(size_t)s]);
			int hi = (int)min<long long>(curMax + v, maxA);
			for (int s = hi; s >= v; s--) dp[s].add(dp[s - v]);
			Big newOv = dp[OV];
			newOv.add(dp[OV]);
			newOv.add(crossing);
			dp[OV] = newOv;
			curMax = min<long long>(maxA, curMax + v);
			total.mulSmall(2);
		}
		i = j;
	}
	cout << ans.str() << "\n";
	return 0;
}
