// J223 Ice Cream: David holds 1/2/5-dollar coins and buys one scoop
// at each of two shops, in either order. A shop returns change for
// an overpayment z greedily: (z mod 2) 1-coins, ((z mod 5) / 2)
// 2-coins and (z / 5) 5-coins. Minimise the number of shops that give
// change. Buying both is possible iff the total value covers both
// prices (hand over everything, twice). An exact payment from given
// holdings is decided in O(1): try using as many 5-coins as possible,
// or one fewer (in the large-remainder regime the 1-coins needed
// decrease with more 5s; in the small-remainder regime only parity
// matters). Then: 0 change shops -- search the number of 5-coins in
// A's exact payment (for a fixed count, A using the most 2-coins
// never harms B's exact payment); 1 change shop -- either the first
// shop pays exactly and the second is handed all remaining coins, or
// the first shop overpays by a small amount z (converting
// denominations through the change) and the second pays exactly;
// 2 change shops -- hand over everything at both shops.
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
struct Pay { i64 a = 0, b = 0, c = 0; }; // counts of 1, 2, 5
i64 value(const Pay& p) { return p.a + 2 * p.b + 5 * p.c; }
Pay changeOf(i64 z) { return Pay{(z % 5) % 2, (z % 5) / 2, z / 5}; }
Pay sub(const Pay& x, const Pay& y) { return Pay{x.a - y.a, x.b - y.b, x.c - y.c}; }
Pay add(const Pay& x, const Pay& y) { return Pay{x.a + y.a, x.b + y.b, x.c + y.c}; }

// Exact payment of X from holdings (s1, s2, s5); on success fills out.
bool exactPay(i64 X, i64 s1, i64 s2, i64 s5, Pay& out) {
	i64 cmax = min(s5, X / 5);
	for (i64 c = cmax; c >= max(cmax - 1, 0LL); c--) {
		i64 rem = X - 5 * c;
		i64 b = min(s2, rem / 2);
		i64 a = rem - 2 * b;
		if (a <= s1) { out = Pay{a, b, c}; return true; }
	}
	return false;
}

i64 S1, S2, S5, XA, XB;

// 0 change shops: both pay exactly. Search cA = 5-coins used by A.
bool zeroChange(Pay& pA, Pay& pB) {
	i64 cmaxA = min(S5, XA / 5);
	auto tryCA = [&](i64 cA) -> bool {
		if (cA < 0 || cA > cmaxA) return false;
		i64 rem = XA - 5 * cA;
		i64 b = min(S2, rem / 2);
		i64 a = rem - 2 * b;
		if (a > S1) return false;
		Pay cand{a, b, cA};
		Pay rest = sub(Pay{S1, S2, S5}, cand);
		Pay pb;
		if (exactPay(XB, rest.a, rest.b, rest.c, pb)) { pA = cand; pB = pb; return true; }
		return false;
	};
	// candidate cA values first
	vector<i64> cand;
	auto push = [&](i64 c) { cand.push_back(c); };
	push(0); push(1); push(2);
	push(cmaxA); push(cmaxA - 1); push(cmaxA - 2);
	// near the point where A's remainder crosses 2*S2
	i64 cross = (XA - 2 * S2) / 5;
	for (i64 d = -3; d <= 3; d++) push(cross + d);
	// near the point where B's remaining 5-coins cross B's own maximum
	i64 crossB = S5 - min(S5, XB / 5);
	for (i64 d = -3; d <= 3; d++) push(crossB + d);
	sort(cand.begin(), cand.end());
	cand.erase(unique(cand.begin(), cand.end()), cand.end());
	for (i64 c : cand) if (tryCA(c)) return true;
	// fallback: full scan (early exit on success)
	for (i64 c = 0; c <= cmaxA; c++) if (tryCA(c)) return true;
	return false;
}

// First shop (price XF) pays exactly; second (price XG) gets all the
// remaining coins. Fills payments for first and second.
bool oneChangeExactFirst(i64 XF, i64 XG, Pay& pF, Pay& pG) {
	Pay pf;
	if (!exactPay(XF, S1, S2, S5, pf)) return false;
	pF = pf;
	pG = sub(Pay{S1, S2, S5}, pf);
	return value(pG) >= XG;
}

// First shop overpays by z; second pays exactly from what remains
// plus the change. Fills payments for first and second.
bool oneChangeOverpayFirst(i64 XF, i64 XG, Pay& pF, Pay& pG) {
	i64 V = S1 + 2 * S2 + 5 * S5;
	vector<i64> zs;
	for (i64 z = 1; z <= 9; z++) zs.push_back(z);
	if (V - XF > 9) zs.push_back(V - XF); // hand over everything
	for (i64 z : zs) {
		if (z < 1) continue;
		i64 Y = XF + z;
		i64 clo = max(0LL, (Y - S1 - 2 * S2 + 4) / 5);
		i64 chi = min(S5, Y / 5);
		vector<i64> cs = {clo, clo + 1, chi - 1, chi};
		sort(cs.begin(), cs.end());
		cs.erase(unique(cs.begin(), cs.end()), cs.end());
		for (i64 c : cs) {
			if (c < clo || c > chi) continue;
			i64 rem = Y - 5 * c;
			i64 blo = max(0LL, (rem - S1 + 1) / 2);
			i64 bhi = min(S2, rem / 2);
			for (i64 b : {blo, bhi}) {
				if (b < blo || b > bhi) continue;
				i64 a = rem - 2 * b;
				if (a < 0 || a > S1) continue;
				Pay p{a, b, c};
				Pay hold = add(sub(Pay{S1, S2, S5}, p), changeOf(z));
				Pay pg;
				if (exactPay(XG, hold.a, hold.b, hold.c, pg)) { pF = p; pG = pg; return true; }
			}
		}
	}
	return false;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!(cin >> S1 >> S2 >> S5)) return 0;
	cin >> XA >> XB;
	i64 V = S1 + 2 * S2 + 5 * S5;
	if (V < XA + XB) {
		cout << "Impossible\n";
		return 0;
	}
	Pay pA, pB;
	auto printPlan = [&](int changes, char first, const Pay& pa, const Pay& pb) {
		cout << "Possible\n" << changes << "\n" << first << "\n";
		cout << pa.a << ' ' << pa.b << ' ' << pa.c << "\n";
		cout << pb.a << ' ' << pb.b << ' ' << pb.c << "\n";
	};
	if (zeroChange(pA, pB)) { printPlan(0, 'A', pA, pB); return 0; }
	Pay pF, pG;
	if (oneChangeExactFirst(XA, XB, pF, pG)) {
		int ch = (value(pG) > XB) ? 1 : 0;
		printPlan(ch, 'A', pF, pG); return 0;
	}
	if (oneChangeExactFirst(XB, XA, pF, pG)) {
		int ch = (value(pG) > XA) ? 1 : 0;
		printPlan(ch, 'B', pG, pF); return 0;
	}
	if (oneChangeOverpayFirst(XA, XB, pF, pG)) { printPlan(1, 'A', pF, pG); return 0; }
	if (oneChangeOverpayFirst(XB, XA, pF, pG)) { printPlan(1, 'B', pG, pF); return 0; }
	// Two change shops: hand over everything at A, then everything
	// received (plus anything left, which is nothing) at B.
	Pay all{S1, S2, S5};
	Pay ch1 = changeOf(V - XA);
	int changes = (V > XA ? 1 : 0) + (value(ch1) > XB ? 1 : 0);
	printPlan(changes, 'A', all, ch1);
	return 0;
}
