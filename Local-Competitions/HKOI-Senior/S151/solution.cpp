// S151 Promotion Period
// Eating every apple is always at least as good, so eat the R + G
// initial apples for R*P + G*Q happiness and R red / G green seeds.
// Trading for a red apple and eating it nets -(W-1) red and -X green
// seeds for +P; green nets -Y red and -(Z-1) green for +Q. If a red
// trades and b green trades happen, the seed balances are
//   fr = R - a(W-1) - bY >= 0,  fg = G - aX - b(Z-1) >= 0.
// Balances alone are NOT sufficient: a trade must be affordable before
// the eaten apple returns its seed. Reversing the process (start from
// (fr, fg), undo trades) shows an extra "unlock" condition: undoing a
// red trade needs a spare red seed (fr >= 1 at that moment), undoing a
// green trade a spare green seed; undoing trades only adds seeds (for
// W, Z >= 1), and one colour's undo can produce the other colour's
// spare seed (X or Y per trade). This gives the exact feasibility test
// below (for W = 0 or Z = 0 only the balances are enforced).
// Maximising aP + bQ over the two balance constraints: for fixed a the
// best b is the min of the two floors, and vice versa. Along a residue
// class of a modulo Y, the objective on the first edge is linear in the
// class parameter and the second constraint is a single interval, so
// class endpoints are optimal; symmetrically modulo X on the other
// edge. Small ranges are scanned directly; a large modulus forces the
// complementary range to be small. Candidates are filtered by the
// exact feasibility test.
#include <bits/stdc++.h>
using namespace std;
using i128 = __int128_t;
const long long INF64 = (long long)4e18;

static long long floorDiv(i128 a, long long b) { // b > 0
	if (b < 0) a = -a, b = -b;
	if (a >= 0) return (long long)(a / b);
	return -(long long)((-a + b - 1) / b);
}
static long long ceilDiv(i128 a, long long b) { // b > 0
	if (a >= 0) return (long long)((a + b - 1) / b);
	return -(long long)((-a) / b);
}

long long R, G, W, X, Y, Z, P, Q;
long long cR, cG; // W-1, Z-1
long long Amax, Bmax;
i128 best = 0;

static bool feasible(long long a, long long b) {
	i128 fr = (i128)R - (i128)a * cR - (i128)b * Y;
	i128 fg = (i128)G - (i128)a * X - (i128)b * cG;
	if (fr < 0 || fg < 0) return false;
	if (a == 0 && b == 0) return true;
	if (W == 0 || Z == 0) return true; // balances only (see header)
	bool runlock, gunlock;
	if (fr >= 1 && fg >= 1) { runlock = gunlock = true; }
	else if (fr >= 1) { runlock = true; gunlock = (a >= 1 && X >= 1); }
	else if (fg >= 1) { gunlock = true; runlock = (b >= 1 && Y >= 1); }
	else { runlock = gunlock = false; }
	return (a == 0 || runlock) && (b == 0 || gunlock);
}
static void consider(long long a, long long b) {
	if (a < 0 || b < 0) return;
	if (!feasible(a, b)) return;
	i128 v = (i128)a * P + (i128)b * Q;
	if (v > best) best = v;
}
// best b for this a (min of the two floors), plus step-backs
static void evalA(long long a) {
	if (a < 0 || a > Amax) return;
	i128 b = -1;
	if (Y >= 1) {
		i128 rem = (i128)R - (i128)cR * a;
		if (rem < 0) return;
		b = rem / Y;
	}
	if (cG >= 1) {
		i128 rem = (i128)G - (i128)X * a;
		if (rem < 0) return;
		i128 bb = rem / cG;
		b = (b < 0 || bb < b) ? bb : b;
	}
	if (b < 0) b = 0; // b in no constraint: free trades; 0 is optimal unless unbounded (P/Q > 0 with a free profitable trade), which the problem excludes
	long long bb = b > INF64 ? INF64 : (long long)b;
	consider(a, bb); consider(a, bb - 1); consider(a, bb - 2);
}
// best a for this b, plus step-backs
static void evalB(long long b) {
	if (b < 0 || b > Bmax) return;
	i128 a = -1;
	if (cR >= 1) {
		i128 rem = (i128)R - (i128)Y * b;
		if (rem < 0) return;
		a = rem / cR;
	}
	if (X >= 1) {
		i128 rem = (i128)G - (i128)cG * b;
		if (rem < 0) return;
		i128 aa = rem / X;
		a = (a < 0 || aa < a) ? aa : a;
	}
	if (a < 0) a = 0; // a in no constraint: see evalA
	long long aa = a > INF64 ? INF64 : (long long)a;
	consider(aa, b); consider(aa - 1, b); consider(aa - 2, b);
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!(cin >> R >> G >> W >> X >> Y >> Z >> P >> Q)) return 0;
	cR = W - 1; cG = Z - 1;
	Amax = INF64; Bmax = INF64;
	if (cR >= 1) Amax = min(Amax, R / cR);
	if (X >= 1) Amax = min(Amax, G / X);
	if (Y >= 1) Bmax = min(Bmax, R / Y);
	if (cG >= 1) Bmax = min(Bmax, G / cG);
	const long long LIM = 3000000;
	bool directA = Amax <= LIM, directB = Bmax <= LIM;
	if (directA) for (long long a = 0; a <= Amax; a++) evalA(a);
	if (directB) for (long long b = 0; b <= Bmax; b++) evalB(b);
	// residue classes of a modulo Y (edge 1), when a-range is large
	if (!directA && Y >= 1 && Y <= LIM && Amax < INF64) {
		i128 D = (i128)X * Y - (i128)cG * cR;
		long long rlim = min(Y - 1, Amax);
		for (long long rho = 0; rho <= rlim; rho++) {
			i128 rem = (i128)R - (i128)cR * rho;
			if (rem < 0) break;
			long long Brho = (long long)(rem / Y);
			long long thi = (Amax - rho) / Y;
			i128 RHS = (i128)G - (i128)X * rho - (i128)cG * Brho;
			long long tlo = 0, thi2 = thi;
			if (D > 0) {
				thi2 = min(thi2, floorDiv(RHS, (long long)D));
			} else if (D < 0) {
				// t*D <= RHS  <=>  t >= ceil(RHS/D) = -floor(RHS/(-D))
				tlo = max(tlo, -floorDiv(RHS, (long long)(-D)));
			} else {
				if (RHS < 0) continue;
			}
			if (tlo > thi2) continue;
			long long cand[6] = {tlo, tlo + 1, tlo + 2, thi2 - 2, thi2 - 1, thi2};
			for (long long t : cand) if (t >= tlo && t <= thi2) evalA(rho + Y * t);
		}
	}
	// residue classes of b modulo X (edge 2), when b-range is large
	if (!directB && X >= 1 && X <= LIM && Bmax < INF64) {
		i128 D = (i128)X * Y - (i128)cG * cR;
		long long rlim = min(X - 1, Bmax);
		for (long long sig = 0; sig <= rlim; sig++) {
			i128 rem = (i128)G - (i128)cG * sig;
			if (rem < 0) break;
			long long Asig = (long long)(rem / X);
			long long shi = (Bmax - sig) / X;
			i128 RHS = (i128)R - (i128)cR * Asig - (i128)Y * sig;
			long long slo = 0, shi2 = shi;
			if (D > 0) {
				shi2 = min(shi2, floorDiv(RHS, (long long)D));
			} else if (D < 0) {
				slo = max(slo, -floorDiv(RHS, (long long)(-D)));
			} else {
				if (RHS < 0) continue;
			}
			if (slo > shi2) continue;
			long long cand[6] = {slo, slo + 1, slo + 2, shi2 - 2, shi2 - 1, shi2};
			for (long long s : cand) if (s >= slo && s <= shi2) evalB(sig + X * s);
		}
	}
	consider(0, 0);
	i128 ans = (i128)R * P + (i128)G * Q + best;
	long long out = (long long)ans;
	cout << out << "\n";
	return 0;
}
