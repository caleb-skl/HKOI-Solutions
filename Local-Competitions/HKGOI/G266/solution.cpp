// G266 Full Speed Ahead
// For a fixed trip length T, the achievable distance sums form a
// contiguous interval [lo(T), hi(T)]:
//  - lo(T): the pointwise smallest valid sequence descends as
//    fast as allowed, S_i = max(0, S0 - iA); it can end with
//    S_T <= A iff S0 - T*A <= A. Its sum is a truncated
//    arithmetic progression.
//  - hi(T): the pointwise largest valid sequence is the
//    envelope E_i = min(M, S0 + iA, A + (T - i)A) (start ramp,
//    ceiling, and the descent needed to finish), which is itself
//    a valid sequence; its sum is evaluated by splitting at the
//    pairwise crossing points of the three bounds.
// Both bounds are nondecreasing in T. The minimum feasible T is
// therefore max(T_end, smallest T with hi(T) >= D), provided
// lo of that T does not already exceed D; otherwise no T works
// (lo only grows further) and the answer is -1.
#include <bits/stdc++.h>
using namespace std;
using i128 = __int128_t;
static long long llgcd(long long a, long long b) { return std::gcd(a, b); }
// sum of max(0, S0 - i*A) for i = 1..T
static i128 loSum(long long T, long long S0, long long A) {
	if (S0 <= 0) return 0;
	long long q = (S0 - 1) / A; // number of positive terms
	long long t = min(T, q);
	// sum_{i=1}^{t} (S0 - iA) = t*S0 - A*t(t+1)/2
	return (i128)t * S0 - (i128)A * t * (t + 1) / 2;
}
// sum of min(M, S0 + iA, A + (T - i)A) for i = 1..T
static i128 hiSum(long long T, long long S0, long long M, long long A) {
	// breakpoints where the binding bound can change:
	// U_i = M at i = ceil((M - S0)/A); V_i = M at i = T - (M - A)/A;
	// U_i = V_i at i = ceil((A + T*A - S0) / (2A)).
	vector<long long> pts = {1, T + 1};
	auto addPt = [&](long long v) {
		if (v > 1 && v < T + 1) pts.push_back(v);
		if (v + 1 > 1 && v + 1 < T + 1) pts.push_back(v + 1);
	};
	if (M > S0) addPt((M - S0 + A - 1) / A);
	else addPt(1);
	addPt(T - (M - A) / A);
	{
		long long num = A + T * A - S0; // >= 0? A + TA - S0 could be <= 0
		long long v = num <= 0 ? 1 : (num + 2 * A - 1) / (2 * A);
		addPt(v);
	}
	sort(pts.begin(), pts.end());
	pts.erase(unique(pts.begin(), pts.end()), pts.end());
	i128 total = 0;
	for (size_t k = 0; k + 1 < pts.size(); k++) {
		long long l = pts[k], r = pts[k + 1] - 1; // inclusive range
		if (l > r) continue;
		// the binding bound is constant on [l, r]; identify it at l
		auto U = [&](long long i) { return (i128)S0 + (i128)i * A; };
		auto V = [&](long long i) { return (i128)A + (i128)(T - i) * A; };
		i128 atL = min({(i128)M, U(l), V(l)});
		i128 cnt = (i128)(r - l + 1);
		if (atL == (i128)M && U(l) >= (i128)M && V(l) >= (i128)M) {
			total += (i128)M * cnt;
		} else if (atL == U(l) && U(l) <= V(l)) {
			// arithmetic progression with difference +A
			total += cnt * U(l) + (i128)A * cnt * (cnt - 1) / 2;
		} else {
			// V progression with difference -A
			total += cnt * V(l) - (i128)A * cnt * (cnt - 1) / 2;
		}
	}
	return total;
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long D, S0, M, A;
	if (!(cin >> D)) return 0;
	cin >> S0 >> M >> A;
	// smallest T whose ending constraint can hold: S0 - T*A <= A
	long long Tend = 1;
	if (S0 > A) Tend = (S0 - A + A - 1) / A;
	// smallest T with hi(T) >= D (hi is nondecreasing; hi(T) ~ M*T)
	long long lo = Tend, hi = Tend, cap = (long long)4e18;
	while (hiSum(hi, S0, M, A) < (i128)D) {
		if (hi >= cap / 2) { hi = cap; break; }
		hi = hi > cap / 2 ? cap : hi * 2 + 1;
		if (hi < Tend) hi = Tend;
	}
	while (lo < hi) {
		long long mid = lo + (hi - lo) / 2;
		if (hiSum(mid, S0, M, A) >= (i128)D) hi = mid;
		else lo = mid + 1;
	}
	long long T = lo;
	if (hiSum(T, S0, M, A) < (i128)D || loSum(T, S0, A) > (i128)D) {
		cout << -1 << "\n";
	} else {
		cout << T << "\n";
	}
	return 0;
}
