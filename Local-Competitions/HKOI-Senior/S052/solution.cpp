// S052 Land
// Orthogonal simple polygon; find the smallest integer K whose
// vertical line x = K splits the polygon into two parts (either
// may be disconnected) of equal total perimeter.
// Sweep the distinct vertex x-coordinates xs[]. Between xs[j] and
// xs[j+1] the cross-section S_j is constant, the set of spanning
// horizontal edges is constant, and the left perimeter is linear:
//   L(K) = C_j + s_j * K,   D(K) = L - R = 2 L(K) - P - 2 S_j.
// At a vertex line x = xs[j] the left perimeter is computed
// exactly: original vertical edges left of the line, vertical
// edges on the line whose interior side is west, left portions of
// horizontal edges, plus the cut length S_{j-1} minus the spans of
// those on-line west-interior edges; symmetrically for the right.
// Cross-sections update across a vertex line by
//   S_j = S_{j-1} + (east-interior edge length) - (west-interior)
// at xs[j]. All aggregates are maintained with grouped events in
// O(N log N).
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<ll> xs(N), ys(N);
	for (int i = 0; i < N; i++) cin >> xs[i] >> ys[i];
	ll A2 = 0, P = 0;
	struct HEdge { ll lo, hi, y; };
	struct VEdge { ll x, len; bool west; };
	vector<HEdge> hs;
	vector<VEdge> vs;
	// First pass: total signed area (orientation) and perimeter.
	// The interior side of a vertical edge depends on the TOTAL
	// orientation - using a partially accumulated area here was a
	// real bug caught by random testing.
	for (int i = 0; i < N; i++) {
		int j = (i + 1) % N;
		A2 += xs[i] * ys[j] - xs[j] * ys[i];
		P += llabs(xs[j] - xs[i]) + llabs(ys[j] - ys[i]);
	}
	for (int i = 0; i < N; i++) {
		int j = (i + 1) % N;
		ll x1 = xs[i], y1 = ys[i], x2 = xs[j], y2 = ys[j];
		if (y1 == y2) hs.push_back({min(x1, x2), max(x1, x2), y1});
		else {
			// directed edge (x1,y1) -> (x2,y2); CCW (A2>0): interior is left
			bool up = y2 > y1;
			bool west = (A2 > 0) == up;
			vs.push_back({x1, llabs(y2 - y1), west});
		}
	}
	bool ccw = A2 > 0;
	(void)ccw;
	// distinct sorted vertex x-coordinates
	vector<ll> ux = xs;
	sort(ux.begin(), ux.end());
	ux.erase(unique(ux.begin(), ux.end()), ux.end());
	int X = (int)ux.size();
	unordered_map<ll, int> xidx;
	for (int i = 0; i < X; i++) xidx[ux[i]] = i;
	// grouped events per distinct x
	vector<ll> vTot(X, 0), vWest(X, 0);       // vertical edges at x
	for (auto &e : vs) {
		int id = xidx[e.x];
		vTot[id] += e.len;
		if (e.west) vWest[id] += e.len;
	}
	vector<ll> hEndLen(X, 0);                // horizontal edges with hi == x: total length
	vector<ll> hStartCnt(X, 0), hStartLo(X, 0); // edges with lo == x
	vector<ll> hEndCnt(X, 0);                // edges with hi == x: count (for spanning removal)
	for (auto &e : hs) {
		int li = xidx[e.lo], hi_ = xidx[e.hi];
		hEndLen[hi_] += e.hi - e.lo;
		hStartCnt[li] += 1;
		hStartLo[li] += e.lo;
		hEndCnt[hi_] += 1;
	}
	// prefix aggregates
	vector<ll> vLe(X, 0), endLenLe(X, 0);
	for (int j = 0; j < X; j++) {
		vLe[j] = vTot[j] + (j ? vLe[j - 1] : 0);
		endLenLe[j] = hEndLen[j] + (j ? endLenLe[j - 1] : 0);
	}
	ll answer = LLONG_MAX;
	vector<ll> S(X, 0); // S[j] = cross-section in strip j (between ux[j], ux[j+1])
	// Sort horizontal edges by lo and by hi; iterate strips maintaining
	// the spanning set (spanCnt, spanLo) and the cross-section.
	sort(hs.begin(), hs.end(), [](const HEdge &a, const HEdge &b) { return a.lo < b.lo; });
	vector<HEdge> byHi = hs;
	sort(byHi.begin(), byHi.end(), [](const HEdge &a, const HEdge &b) { return a.hi < b.hi; });
	size_t pLo = 0, pHi = 0;
	ll spanCnt = 0, spanLo = 0;
	ll cross = 0; // cross-section in current strip
	for (int j = 0; j + 1 < X; j++) {
		// spanning set for strip j: add edges with lo <= ux[j] (lo == ux[j] newly),
		// remove edges with hi <= ux[j] (hi == ux[j] no longer spans)
		while (pLo < hs.size() && hs[pLo].lo <= ux[j]) { spanCnt++; spanLo += hs[pLo].lo; pLo++; }
		while (pHi < byHi.size() && byHi[pHi].hi <= ux[j]) { spanCnt--; spanLo -= byHi[pHi].lo; pHi++; }
		// cross-section in strip j: update across ux[j] from strip j-1
		if (j == 0) cross = (vTot[0] - vWest[0]); // east-interior at min x = all of vTot - west(=0)
		else cross = cross + (vTot[j] - vWest[j]) - vWest[j];
		S[j] = cross;
		ll C = vLe[j] + endLenLe[j] - spanLo; // L(K) = C + cross + spanCnt * K in this strip
		ll D0 = 2 * C - P;                    // D(K) = 2 L(K) - P - 2 cross = D0 + 2 * spanCnt * K (cross cancels)
		if (spanCnt > 0) {
			ll num = -(D0); // need D0 + 2 spanCnt K = 0 -> K = -D0 / (2 spanCnt)
			if (num % (2 * spanCnt) == 0) {
				ll K = num / (2 * spanCnt);
				if (K > ux[j] && K < ux[j + 1]) answer = min(answer, K);
			}
		} else if (D0 == 0) {
			if (ux[j] + 1 < ux[j + 1]) answer = min(answer, ux[j] + 1);
		}
	}
	// vertex lines
	{
		// H(x) for x = ux[j]: endLenLe[j] + sum over {lo < x, hi > x} of (x - lo)
		// = endLenLe[j] + cnt*x - loSum over spanning-at-point set
		// spanning-at-point(ux[j]) = spanning of strip j minus edges with lo == ux[j]
		// Recompute per vertex line with a fresh sweep pointer state:
		size_t qLo = 0, qHi = 0;
		ll sc = 0, sl = 0;
		for (int j = 0; j < X; j++) {
			while (qLo < hs.size() && hs[qLo].lo <= ux[j]) { sc++; sl += hs[qLo].lo; qLo++; }
			while (qHi < byHi.size() && byHi[qHi].hi <= ux[j]) { sc--; sl -= byHi[qHi].lo; qHi++; }
			// now (sc, sl) = spanning set of strip j (lo <= ux[j], hi > ux[j]);
			// spanning-at-point removes edges with lo == ux[j]:
			ll cntP = sc - hStartCnt[j];
			ll loP = sl - hStartLo[j];
			ll H = endLenLe[j] + cntP * ux[j] - loP;
			ll vLt = vLe[j] - vTot[j];
			ll BL = vLt + vWest[j] + H;
			ll SL = (j == 0 ? 0 : S[j - 1]) - vWest[j];
			ll SR = (j + 1 < X ? S[j] : 0) - (vTot[j] - vWest[j]);
			ll L = BL + SL;
			ll D = 2 * L - P - SL - SR;
			if (D == 0) answer = min(answer, ux[j]);
		}
	}
	cout << answer << "\n";
	return 0;
}
