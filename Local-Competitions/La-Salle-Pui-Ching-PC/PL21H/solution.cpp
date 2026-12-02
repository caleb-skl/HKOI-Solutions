// PL21H - How to Get Rice
// Start at cell 1 with R = 1, K = 1. Step: +1 cell,
// R += 1, K += 1. Jump: +K cells, R *= K.
// The optimum is attained by one of these families
// (verified against an exact (position, K) DP for all
// N <= 400; for K >= 5 the rate ln K / K < ln 3 / 3
// shows those phases are dominated once N >= 25):
//   A(K): step to multiplier K, jump with K as often
//         as possible, finish with steps:
//         value = K^(N/K) + (N mod K).
//   B:    step, jump with K = 2, step (reaching cell 5
//         with R = 5, K = 3), jump with 3, finish with
//         steps: value = 5 * 3^((N-5)/3) + ((N-5) mod 3).
// For N <= 400 all families are compared exactly with
// big integers; above that only K in {2, 3, 4} and B
// can win, and their logarithms are far apart (the
// only exact tie, A(2) vs A(4), has equal values), so
// long-double logarithms select the winner safely.
// The answer is the winning value modulo 1e9 + 7.
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;

// minimal big unsigned (base 1e9 limbs, little-endian):
// only multiply-by-small, add-small and comparison,
// enough to evaluate K^b + r exactly for N <= 400.
struct Big {
	vector<unsigned int> d; // no trailing zero limbs; empty = 0
	Big(unsigned long long v = 0) {
		while (v) { d.push_back(unsigned(v % 1000000000ULL)); v /= 1000000000ULL; }
	}
	void mulSmall(unsigned long long m) {
		unsigned long long carry = 0;
		for (size_t i = 0; i < d.size(); i++) {
			unsigned long long cur = d[i] * m + carry;
			d[i] = unsigned(cur % 1000000000ULL);
			carry = cur / 1000000000ULL;
		}
		while (carry) { d.push_back(unsigned(carry % 1000000000ULL)); carry /= 1000000000ULL; }
	}
	void addSmall(unsigned long long a) {
		unsigned long long carry = a;
		for (size_t i = 0; carry && i < d.size(); i++) {
			unsigned long long cur = (unsigned long long)d[i] + carry;
			d[i] = unsigned(cur % 1000000000ULL);
			carry = cur / 1000000000ULL;
		}
		while (carry) { d.push_back(unsigned(carry % 1000000000ULL)); carry /= 1000000000ULL; }
	}
	int cmp(const Big& o) const {
		if (d.size() != o.d.size()) return d.size() < o.d.size() ? -1 : 1;
		for (size_t i = d.size(); i-- > 0;)
			if (d[i] != o.d[i]) return d[i] < o.d[i] ? -1 : 1;
		return 0;
	}
};

long long modpow(long long b, long long e) {
	long long r = 1;
	while (e) {
		if (e & 1) r = r * b % MOD;
		b = b * b % MOD;
		e >>= 1;
	}
	return r;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long N;
	if (!(cin >> N)) return 0;
	if (N == 1) { cout << 1 << "\n"; return 0; }
	if (N <= 400) {
		Big best(0);
		long long bestK = -1; // >= 2: A(K); -2: family B
		for (long long K = 2; K <= N; K++) {
			long long b = N / K;
			Big val(1);
			for (long long i = 0; i < b; i++) val.mulSmall((unsigned long long)K);
			val.addSmall((unsigned long long)(N - K * b));
			if (val.cmp(best) > 0) { best = val; bestK = K; }
		}
		if (N >= 5) {
			long long b = (N - 5) / 3;
			Big val(5);
			for (long long i = 0; i < b; i++) val.mulSmall(3);
			val.addSmall((unsigned long long)(N - 5 - 3 * b));
			if (val.cmp(best) > 0) { best = val; bestK = -2; }
		}
		long long ans;
		if (bestK == -2) {
			long long b = (N - 5) / 3;
			ans = (5 * modpow(3, b) + (N - 5 - 3 * b)) % MOD;
		} else {
			long long b = N / bestK;
			ans = (modpow(bestK % MOD, b) + (N - bestK * b)) % MOD;
		}
		cout << ans << "\n";
		return 0;
	}
	// N > 400: contenders A(2), A(3), A(4), B
	struct Cand { long double lg; int kind; long long K; }; // kind 0 = A(K), 1 = B
	vector<Cand> cands;
	for (long long K : {2LL, 3LL, 4LL}) {
		long long b = N / K;
		long double lg = (long double)b * logl((long double)K) + logl(1.0L + (long double)(N - K * b) / powl((long double)K, (long double)b));
		cands.push_back({lg, 0, K});
	}
	{
		long long b = (N - 5) / 3;
		long double lg = logl(5.0L) + (long double)b * logl(3.0L) + logl(1.0L + (long double)(N - 5 - 3 * b) / (5.0L * powl(3.0L, (long double)b)));
		cands.push_back({lg, 1, 3});
	}
	auto win = *max_element(cands.begin(), cands.end(), [](const Cand& a, const Cand& b) { return a.lg < b.lg; });
	long long ans;
	if (win.kind == 1) {
		long long b = (N - 5) / 3;
		ans = (5 * modpow(3, b) + (N - 5 - 3 * b)) % MOD;
	} else {
		long long b = N / win.K;
		ans = (modpow(win.K % MOD, b) + (N - win.K * b)) % MOD;
	}
	cout << ans << "\n";
	return 0;
}
