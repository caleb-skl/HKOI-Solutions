// NP2024 - WeChat steps
// Dimensions evolve independently. For dimension j let p_j(t) be its walk
// (prefix sums of the steps that move j), R_j(t) = max p_j - min p_j over
// [0, t]. A start coordinate x in dimension j survives t steps iff
// x + p_j stays in [1, w_j] throughout, i.e. iff x lies in an interval of
// length cnt_j(t) = max(0, w_j - R_j(t)). The exit time of a combined start
// is min_j T_j, so the answer is sum_{t>=0} prod_j cnt_j(t).
//
// The walk is n-periodic. Write t = qn + s. For q = 0 the cnt_j(s) are
// maintained directly. For q >= 1, with Delta_j the per-period drift of
// dimension j, cnt_j(qn+s) = max(0, L_j(s) - (q-1)|Delta_j|), where
// L_j(s) = cnt_j(n+s) computed from the period's prefix extremes:
//   Delta > 0: L = w + mn - max(pmax(s), MX - Delta) - Delta
//   Delta < 0: L = w - MX + min(pmin(s), mn - Delta) + Delta
//   Delta = 0: L = w - (MX - mn)
// For fixed s the product over j of these linear factors is a polynomial
// in q' = q-1 of degree D* = #{j : Delta_j != 0} <= 10, positive exactly
// for q' < Q_s = min_j ceil(L_j / |Delta_j|); its prefix sum is evaluated
// at Q_s by Lagrange interpolation on consecutive points.
// Output -1 iff every dimension has Delta_j = 0 and w_j > MX_j - mn_j
// (some start coordinate then never leaves).
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;

long long modpow(long long a, long long e = MOD - 2) {
	long long r = 1;
	while (e) {
		if (e & 1) r = r * a % MOD;
		a = a * a % MOD;
		e >>= 1;
	}
	return r;
}

int main() {
	if (!freopen("walk.in", "r", stdin)) return 0;
	if (!freopen("walk.out", "w", stdout)) return 0;
	int n, k;
	if (scanf("%d %d", &n, &k) != 2) return 0;
	vector<long long> w(k);
	for (int j = 0; j < k; j++) scanf("%lld", &w[j]);
	vector<int> c(n);
	vector<long long> d(n);
	for (int i = 0; i < n; i++) {
		scanf("%d %lld", &c[i], &d[i]);
		--c[i];
	}
	// per-dimension period drift and internal prefix extremes
	vector<long long> Delta(k, 0), MX(k, 0), MN(k, 0), cur(k, 0);
	for (int i = 0; i < n; i++) {
		int j = c[i];
		cur[j] += d[i];
		Delta[j] += d[i];
		MX[j] = max(MX[j], cur[j]);
		MN[j] = min(MN[j], cur[j]);
	}
	// -1 check
	bool never = true;
	for (int j = 0; j < k; j++)
		if (Delta[j] != 0 || w[j] <= MX[j] - MN[j]) never = false;
	if (never) {
		printf("-1\n");
		return 0;
	}
	long long answer = 0;
	// ---- q = 0 terms: t = s for s = 0..n-1 ----
	{
		fill(cur.begin(), cur.end(), 0);
		vector<long long> pmax(k, 0), pmin(k, 0), cnt(k);
		long long prod = 1;
		int zeros = 0;
		for (int j = 0; j < k; j++) {
			cnt[j] = w[j];
			prod = prod * (w[j] % MOD) % MOD;
		}
		for (int s = 0; s < n; s++) {
			answer += (zeros ? 0 : prod);
			if (answer >= (1LL << 62)) answer %= MOD;
			int j = c[s];
			cur[j] += d[s];
			pmax[j] = max(pmax[j], cur[j]);
			pmin[j] = min(pmin[j], cur[j]);
			long long nc = w[j] - (pmax[j] - pmin[j]);
			if (nc < 0) nc = 0;
			long long oc = cnt[j];
			if (oc == 0) zeros--;
			else prod = prod * modpow(oc) % MOD;
			if (nc == 0) zeros++;
			else prod = prod * (nc % MOD) % MOD;
			cnt[j] = nc;
		}
		answer %= MOD;
	}
	// ---- q >= 1 terms ----
	int Dstar = 0;
	for (int j = 0; j < k; j++) if (Delta[j] != 0) Dstar++;
	if (Dstar > 0) {
		int L = Dstar + 1; // prefix-sum polynomial has degree Dstar+1
		vector<long long> fact(L + 1), invfact(L + 1);
		fact[0] = 1;
		for (int i = 1; i <= L; i++) fact[i] = fact[i - 1] * i % MOD;
		invfact[L] = modpow(fact[L]);
		for (int i = L; i > 0; i--) invfact[i - 1] = invfact[i] * i % MOD;
		fill(cur.begin(), cur.end(), 0);
		vector<long long> pmax(k, 0), pmin(k, 0);
		vector<long long> Lj(k), y(L + 1), pre(L + 1), suf(L + 1);
		for (int s = 0; s < n; s++) {
			// build L_j(s) from current pmax/pmin (prefix up to time s)
			bool bad = false;
			long long Q = LLONG_MAX;
			long long constProd = 1;
			for (int j = 0; j < k; j++) {
				long long Lj_;
				if (Delta[j] > 0) {
					long long A = max(pmax[j], MX[j] - Delta[j]);
					Lj_ = w[j] + MN[j] - A - Delta[j];
				} else if (Delta[j] < 0) {
					long long B = min(pmin[j], MN[j] - Delta[j]);
					Lj_ = w[j] - MX[j] + B + Delta[j];
				} else {
					Lj_ = w[j] - (MX[j] - MN[j]);
				}
				Lj[j] = Lj_;
				if (Delta[j] == 0) {
					if (Lj_ <= 0) { bad = true; break; }
					constProd = constProd * (Lj_ % MOD) % MOD;
				} else {
					if (Lj_ <= 0) { bad = true; break; }
					long long dj = llabs(Delta[j]);
					long long qq = (Lj_ + dj - 1) / dj;
					if (qq < Q) Q = qq;
				}
			}
			if (!bad) {
				// prefix sums y[i] = sum_{q'<i} f(q'), i = 0..L
				y[0] = 0;
				for (int i = 1; i <= L; i++) {
					long long qp = i - 1;
					long long f = constProd;
					for (int j = 0; j < k; j++) {
						if (Delta[j] == 0) continue;
						long long fac = (Lj[j] - qp * llabs(Delta[j])) % MOD;
						if (fac < 0) fac += MOD;
						f = f * fac % MOD;
					}
					y[i] = (y[i - 1] + f) % MOD;
				}
				long long add;
				if (Q <= L) {
					add = y[Q];
				} else {
					// Lagrange at x = Q on points 0..L
					for (int i = 0; i <= L; i++) {
						long long v = (Q - i) % MOD;
						pre[i] = v * (i ? pre[i - 1] : 1) % MOD;
					}
					for (int i = L; i >= 0; i--) {
						long long v = (Q - i) % MOD;
						suf[i] = v * (i < L ? suf[i + 1] : 1) % MOD;
					}
					long long res = 0;
					for (int i = 0; i <= L; i++) {
						long long num = 1;
						if (i > 0) num = num * pre[i - 1] % MOD;
						if (i < L) num = num * suf[i + 1] % MOD;
						long long den = invfact[i] * invfact[L - i] % MOD;
						long long term = y[i] * num % MOD * den % MOD;
						if ((L - i) & 1) res = (res - term + MOD) % MOD;
						else res = (res + term) % MOD;
					}
					add = res;
				}
				answer += add;
				if (answer >= (1LL << 62)) answer %= MOD;
			}
			// advance prefix state by step s
			int j = c[s];
			cur[j] += d[s];
			pmax[j] = max(pmax[j], cur[j]);
			pmin[j] = min(pmin[j], cur[j]);
		}
		answer %= MOD;
	}
	printf("%lld\n", answer % MOD);
	return 0;
}
