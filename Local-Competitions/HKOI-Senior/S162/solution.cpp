// S162 Robos' Feast
// The colour of (x, y) is (|x| + |y|) mod 4.
// Type 1 (axis-aligned rectangle): |x| + |y| mod 4 splits as
// (|x| mod 4 + |y| mod 4) mod 4, and the counts of |x| mod 4 over an
// interval are O(1) (split at 0, count an arithmetic progression), so
// the rectangle count is a 4x4 convolution of the two 1-D counts.
// Type 2 (45-degree rectangle): with u = x + y, v = x - y the region is
// an axis-aligned rectangle in (u, v), integer points are exactly
// u = v (mod 2), and |x| + |y| = max(|u|, |v|). Let Phi(M) be the
// number of points of the rectangle with |u| <= M and |v| <= M (an
// O(1) parity count over the clipped rectangle). The answer is
// sum_m T_{m mod 4} (Phi(m) - Phi(m-1)). Phi's clipping pattern changes
// only at m in {|u1|, |u2|, |v1|, |v2|}; between consecutive critical
// values, Phi along each residue class mod 4 is a quadratic polynomial,
// so the sums of Phi over a class are evaluated by three-point
// interpolation and Faulhaber formulas in __int128.
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
using i128 = __int128_t;

static int64 floorDiv(int64 a, int64 b) { // b > 0
	return a >= 0 ? a / b : -((-a + b - 1) / b);
}
// #{x in [lo, hi] : x = r (mod m)}
static int64 countMod(int64 lo, int64 hi, int64 r, int64 m) {
	if (lo > hi) return 0;
	return floorDiv(hi - r, m) - floorDiv(lo - 1 - r, m);
}

// ---------- type 1 ----------
static array<int64,4> absMod4Counts(int64 lo, int64 hi) {
	array<int64,4> c = {0, 0, 0, 0};
	if (hi >= 0) {
		int64 l = max<int64>(lo, 0);
		for (int r = 0; r < 4; r++) c[r] += countMod(l, hi, r, 4);
	}
	if (lo <= -1) {
		int64 h = min<int64>(hi, -1);
		for (int r = 0; r < 4; r++) c[r] += countMod(lo, h, (4 - r) % 4, 4);
	}
	return c;
}

// ---------- type 2 ----------
struct Type2 {
	int64 u1, u2, v1, v2;
	int64 T[4];
	vector<int64> crit; // sorted critical m values incl. 0 and Mmax
	int64 Mmax = 0;

	int64 Phi(int64 M) const {
		if (M < 0) return 0;
		int64 U1 = max(u1, -M), U2 = min(u2, M);
		int64 V1 = max(v1, -M), V2 = min(v2, M);
		if (U1 > U2 || V1 > V2) return 0;
		int64 total = 0;
		for (int p = 0; p < 2; p++)
			total += countMod(U1, U2, p, 2) * countMod(V1, V2, p, 2);
		return total;
	}
	// sum of Phi(m) over m in [a, b] with m = r (mod 4), inside one
	// pattern interval [L, R] (no critical value strictly inside)
	i128 sumPhiInterval(int64 L, int64 R, int r) const {
		if (L > R) return 0;
		int64 m0 = L + ((r - L) % 4 + 4) % 4;
		if (m0 > R) return 0;
		int64 n = (R - m0) / 4 + 1;
		if (n <= 6) {
			i128 s = 0;
			for (int64 t = 0; t < n; t++) s += Phi(m0 + 4 * t);
			return s;
		}
		int64 f0 = Phi(m0), f1 = Phi(m0 + 4), f2 = Phi(m0 + 8);
		i128 A2 = (i128)f2 - 2 * f1 + f0;        // 2*alpha
		i128 B2 = 2 * ((i128)f1 - f0) - A2;      // 2*beta
		i128 nn = n;
		i128 sumT = nn * (nn - 1) / 2;
		i128 sumT2 = (nn - 1) * nn * (2 * nn - 1) / 6;
		i128 twoSum = A2 * sumT2 + B2 * sumT + 2 * (i128)f0 * nn;
		return twoSum / 2;
	}
	// sum of Phi(m) over m in [a, b], m = r (mod 4)
	i128 sumPhi(int64 a, int64 b, int r) const {
		if (a > b) return 0;
		i128 s = 0;
		for (size_t i = 0; i + 1 < crit.size(); i++) {
			int64 L = max(a, crit[i]);
			int64 R = min(b, crit[i + 1] - 1);
			s += sumPhiInterval(L, R, r);
		}
		// last interval [crit.back(), Mmax]
		s += sumPhiInterval(max(a, crit.back()), min(b, Mmax), r);
		return s;
	}
	int64 solve() const {
		i128 ans = 0;
		for (int r = 0; r < 4; r++) {
			i128 s1 = sumPhi(0, Mmax, r);
			i128 s2 = sumPhi(0, Mmax - 1, (r + 3) % 4);
			ans += (i128)T[r] * (s1 - s2);
		}
		return (int64)ans;
	}
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int64 TR, TB, TO, TP;
	if (!(cin >> TR >> TB >> TO >> TP)) return 0;
	int64 T[4] = {TR, TB, TO, TP};
	int Q;
	cin >> Q;
	while (Q--) {
		int C;
		int64 x1, y1, x2, y2;
		cin >> C >> x1 >> y1 >> x2 >> y2;
		if (C == 1) {
			auto cx = absMod4Counts(min(x1, x2), max(x1, x2));
			auto cy = absMod4Counts(min(y1, y2), max(y1, y2));
			int64 ans = 0;
			for (int r = 0; r < 4; r++) {
				i128 s = 0;
				for (int a4 = 0; a4 < 4; a4++) {
					int b4 = (r - a4 + 4) % 4;
					s += (i128)cx[a4] * cy[b4];
				}
				ans += T[r] * (int64)s;
			}
			cout << ans << "\n";
		} else {
			Type2 t2;
			t2.u1 = min(x1 + y1, x2 + y2);
			t2.u2 = max(x1 + y1, x2 + y2);
			t2.v1 = min(x1 - y1, x2 - y2);
			t2.v2 = max(x1 - y1, x2 - y2);
			for (int r = 0; r < 4; r++) t2.T[r] = T[r];
			t2.Mmax = max(max(abs(t2.u1), abs(t2.u2)), max(abs(t2.v1), abs(t2.v2)));
			vector<int64> cs = {0, t2.Mmax, abs(t2.u1), abs(t2.u2), abs(t2.v1), abs(t2.v2)};
			sort(cs.begin(), cs.end());
			cs.erase(unique(cs.begin(), cs.end()), cs.end());
			t2.crit = cs;
			cout << t2.solve() << "\n";
		}
	}
	return 0;
}
