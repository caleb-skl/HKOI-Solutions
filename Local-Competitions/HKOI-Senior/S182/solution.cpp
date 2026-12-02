// S182 Tournament (Variant B - the variant consistently served by the
// judge page; see README about the rotated Variant A)
// Three teams Alpha, Beta, Gamma play a round robin. Given W (win
// points), D (draw points) and each team's total points / goals scored /
// goals conceded, reconstruct any consistent set of match results.
// Matches: AB (Alpha x1, Beta y1), AG (Alpha x2, Gamma y2),
// BG (Beta x3, Gamma y3). The six goal totals give, with t = x1:
//   x2 = SA - t,  y3 = CB - t,  x3 = CG - SA + t,
//   y1 = SA + SB - CG - t,  y2 = CA - SB + CG - SA + t
// (the sixth equation is then equivalent to sum S = sum C).
// Enumerate the 3^3 outcome patterns; each pattern fixes the points and
// turns the three score comparisons into bounds on t:
//   AB: sign(2t - hAB) = oAB, hAB = SA + SB - CG
//   AG: sign(hAG - 2t) = oAG, hAG = 2*SA + SB - CA - CG
//   BG: sign(2t - hBG) = oBG, hBG = SA + CB - CG
// Intersect with the non-negativity bounds; any feasible t works.
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
const int64 INFLL = (int64)4e18;

int64 floorDiv2(int64 h) { // floor(h / 2) for any sign
	return h >= 0 ? h / 2 : -((-h + 1) / 2);
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int64 W, D;
	if (!(cin >> W >> D)) return 0;
	int64 P[3], S[3], C[3];
	for (int i = 0; i < 3; i++) cin >> P[i] >> S[i] >> C[i];
	int64 SA = S[0], SB = S[1], SG = S[2];
	int64 CA = C[0], CB = C[1], CG = C[2];
	if (SA + SB + SG != CA + CB + CG) {
		cout << "Impossible\n";
		return 0;
	}
	int64 hAB = SA + SB - CG;
	int64 hAG = 2 * SA + SB - CA - CG;
	int64 hBG = SA + CB - CG;

	// bound helpers: constrain t so that sign(2t - h) == o (o in {-1,0,1})
	auto constrain = [&](int64 h, int o, int64 &lo, int64 &hi) {
		if (o > 0) lo = max(lo, floorDiv2(h) + 1);          // 2t > h
		else if (o < 0) hi = min(hi, floorDiv2(h - 1));     // 2t < h
		else {                                              // 2t = h
			if (h % 2 != 0) { lo = 1; hi = 0; }
			else { lo = max(lo, h / 2); hi = min(hi, h / 2); }
		}
	};

	for (int oAB = -1; oAB <= 1; oAB++)
	for (int oAG = -1; oAG <= 1; oAG++)
	for (int oBG = -1; oBG <= 1; oBG++) {
		auto pts = [&](int o, bool first) {
			// points for the first-named team if o == +1 etc.
			if (o == 0) return D;
			return ((o > 0) == first) ? W : (int64)0;
		};
		int64 pA = pts(oAB, true) + pts(oAG, true);
		int64 pB = pts(oAB, false) + pts(oBG, true);
		int64 pG = pts(oAG, false) + pts(oBG, false);
		if (pA != P[0] || pB != P[1] || pG != P[2]) continue;
		int64 lo = -INFLL, hi = INFLL;
		// non-negativity of all six goal counts
		lo = max(lo, (int64)0);              // x1 >= 0
		hi = min(hi, SA);                    // x2 >= 0
		hi = min(hi, CB);                    // y3 >= 0
		lo = max(lo, SA - CG);               // x3 >= 0
		hi = min(hi, SA + SB - CG);          // y1 >= 0
		lo = max(lo, SA + SB - CA - CG);     // y2 >= 0
		constrain(hAB, oAB, lo, hi);
		constrain(hAG, -oAG, lo, hi);        // sign(hAG - 2t) = oAG
		constrain(hBG, oBG, lo, hi);
		if (lo > hi) continue;
		int64 t = lo;
		int64 x1 = t, x2 = SA - t, y3 = CB - t;
		int64 x3 = CG - SA + t, y1 = SA + SB - CG - t;
		int64 y2 = CA - SB + CG - SA + t;
		cout << "Alpha " << x1 << " - " << y1 << " Beta\n";
		cout << "Alpha " << x2 << " - " << y2 << " Gamma\n";
		cout << "Beta " << x3 << " - " << y3 << " Gamma\n";
		return 0;
	}
	cout << "Impossible\n";
	return 0;
}
