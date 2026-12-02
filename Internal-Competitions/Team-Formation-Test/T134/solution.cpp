// T134 The Forgotten Triangle (interactive)
// T is a non-obtuse triangle with integer vertices in [-B, B]^2 and
// positive area. A query names a triangle P (32-bit coordinates) and
// returns 1 iff area(T and P) > 0. Find 2*area(T) in <= 350 queries.
//
// All tests are exact; the covering fact used throughout is that
// two apex slivers over any strip cover every |y| <= (2^31-1)/2 > B
// at every point of the strip, and a sliver anchored at an extreme
// edge measures the triangle's extent AT that edge (the pointwise
// slope comparison 1/(LIM - t) < edge slope, which holds because
// every edge endpoint has |coordinate| < LIM, rules out false
// positives from gentle edges).
//  1. Wide-strip tests ("T meets {x > k}", 2 slivers, monotone)
//     plus binary search find maxX and minX (31 steps each).
//  2. In the maxX strip, edge-anchored slivers binary-search the
//     y-extremes of T's intersection with the line x = maxX,
//     recovering the vertex/vertices there; likewise for minX.
//     Non-obtuseness implies every vertex attains an axis extreme
//     value (a vertex attaining none would see the other two
//     vertices in opposite open quadrants, making its angle
//     obtuse), so at most one vertex is then missing.
//  3. A missing vertex attains maxY or minY (possibly sharing an
//     extreme edge with a known vertex): wide-strip searches find
//     the extreme value, and near-edge sliver searches inside the
//     extreme strip find its x-coordinate.
// Worst case about 345 queries; typically far fewer.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll LIM = 2147483647LL; // 2^31 - 1

static ll B;

static int query(ll x0, ll y0, ll x1, ll y1, ll x2, ll y2) {
	cout << "Q " << x0 << ' ' << y0 << ' ' << x1 << ' ' << y1 << ' ' << x2 << ' ' << y2 << "\n" << flush;
	int r;
	cin >> r;
	return r;
}
// Wide-strip tests (monotone).
static bool rightOf(ll k) { // T meets {k < x < B} in positive area
	if (query(k, -LIM, k, LIM, B, 0)) return true;
	return query(B, -LIM, B, LIM, k, 0);
}
static bool leftOf(ll k) { // T meets {-B < x < k} in positive area
	if (query(-B, -LIM, -B, LIM, k, 0)) return true;
	return query(k, -LIM, k, LIM, -B, 0);
}
static bool aboveOf(ll k) { // T meets {k < y < B} in positive area
	if (query(-LIM, k, LIM, k, 0, B)) return true;
	return query(-LIM, B, LIM, B, 0, k);
}
static bool belowOf(ll k) { // T meets {-B < y < k} in positive area
	if (query(-LIM, -B, LIM, -B, 0, k)) return true;
	return query(-LIM, k, LIM, k, 0, -B);
}
// Edge-anchored wedge tests in the extreme unit strips: decide
// whether T's intersection with the extreme line reaches above t
// (or below t). Right strip at edge = maxX, left strip at minX.
static bool wedgeRightAbove(ll e, ll t) { return query(e, t, e, LIM, e - 1, LIM); }
static bool wedgeRightBelow(ll e, ll t) { return query(e, t, e, -LIM, e - 1, -LIM); }
static bool wedgeLeftAbove(ll e, ll t) { return query(e, t, e, LIM, e + 1, LIM); }
static bool wedgeLeftBelow(ll e, ll t) { return query(e, t, e, -LIM, e + 1, -LIM); }

// {yLo, yHi} of T on the extreme line (which: 0 = maxX, 1 = minX).
// Sentinel care: the extreme can sit exactly at -B or B, so the
// searches run over [-B-1, B] and [-B, B+1] respectively.
static pair<ll, ll> wedgeY(ll edge, int which) {
	ll lo = -B - 1, hi = B; // above(lo) = 1, above(hi) = 0
	while (hi - lo > 1) {
		ll mid = lo + (hi - lo) / 2;
		bool a = (which == 0) ? wedgeRightAbove(edge, mid) : wedgeLeftAbove(edge, mid);
		if (a) lo = mid; else hi = mid;
	}
	ll yHi = hi;
	lo = -B; hi = B + 1; // below(lo) = 0, below(hi) = 1
	while (hi - lo > 1) {
		ll mid = lo + (hi - lo) / 2;
		bool b = (which == 0) ? wedgeRightBelow(edge, mid) : wedgeLeftBelow(edge, mid);
		if (b) hi = mid; else lo = mid;
	}
	return {lo, yHi};
}

// Near-edge tests inside an extreme horizontal strip: decide
// whether T has points arbitrarily close to the extreme line
// y = yE with x > t (right tests) or x < t (left tests).
static bool topRightTest(ll yE, ll t) { return query(t, yE, LIM, yE, LIM, yE - 1); }
static bool topLeftTest(ll yE, ll t) { return query(t, yE, -LIM, yE, -LIM, yE - 1); }
static bool botRightTest(ll yE, ll t) { return query(t, yE, LIM, yE, LIM, yE + 1); }
static bool botLeftTest(ll yE, ll t) { return query(t, yE, -LIM, yE, -LIM, yE + 1); }

// Rightmost x attaining the extreme (test(t) = 1 iff t < result).
static ll searchRight(int kind, ll yE, ll minX, ll maxX) {
	ll lo = minX, hi = maxX;
	while (hi - lo > 1) {
		ll mid = lo + (hi - lo) / 2;
		bool a = (kind == 0) ? topRightTest(yE, mid) : botRightTest(yE, mid);
		if (a) lo = mid; else hi = mid;
	}
	return hi;
}
// Leftmost x attaining the extreme (test(t) = 1 iff t > result).
static ll searchLeft(int kind, ll yE, ll minX, ll maxX) {
	ll lo = minX, hi = maxX;
	while (hi - lo > 1) {
		ll mid = lo + (hi - lo) / 2;
		bool a = (kind == 0) ? topLeftTest(yE, mid) : botLeftTest(yE, mid);
		if (a) hi = mid; else lo = mid;
	}
	return lo;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!(cin >> B)) return 0;
	ll lo = -B, hi = B; // rightOf(lo) = 1, rightOf(hi) = 0
	while (hi - lo > 1) {
		ll mid = lo + (hi - lo) / 2;
		if (rightOf(mid)) lo = mid; else hi = mid;
	}
	ll maxX = hi;
	lo = -B; hi = B; // leftOf(lo) = 0, leftOf(hi) = 1
	while (hi - lo > 1) {
		ll mid = lo + (hi - lo) / 2;
		if (leftOf(mid)) hi = mid; else lo = mid;
	}
	ll minX = lo;
	vector<pair<ll, ll>> verts;
	{
		auto [yLo, yHi] = wedgeY(maxX, 0);
		verts.push_back({maxX, yLo});
		if (yHi != yLo) verts.push_back({maxX, yHi});
	}
	{
		auto [yLo, yHi] = wedgeY(minX, 1);
		pair<ll, ll> v1 = {minX, yLo}, v2 = {minX, yHi};
		if (find(verts.begin(), verts.end(), v1) == verts.end()) verts.push_back(v1);
		if (yHi != yLo && find(verts.begin(), verts.end(), v2) == verts.end()) verts.push_back(v2);
	}
	if ((int)verts.size() == 2) {
		ll yTop = max(verts[0].second, verts[1].second);
		ll yBot = min(verts[0].second, verts[1].second);
		ll tx = verts[0].second == yTop ? verts[0].first : verts[1].first; // known top vertex x
		ll bx = verts[0].second == yBot ? verts[0].first : verts[1].first; // known bottom vertex x
		if (aboveOf(yTop)) {
			ll l2 = yTop, h2 = B; // aboveOf(l2) = 1, aboveOf(h2) = 0
			while (h2 - l2 > 1) {
				ll mid = l2 + (h2 - l2) / 2;
				if (aboveOf(mid)) l2 = mid; else h2 = mid;
			}
			ll maxY = h2;
			ll Xx = searchRight(0, maxY, minX, maxX);
			verts.push_back({Xx, maxY});
		} else if (belowOf(yBot)) {
			ll l2 = -B, h2 = yBot; // belowOf(l2) = 0, belowOf(h2) = 1
			while (h2 - l2 > 1) {
				ll mid = l2 + (h2 - l2) / 2;
				if (belowOf(mid)) h2 = mid; else l2 = mid;
			}
			ll minY = l2;
			ll Xx = searchRight(1, minY, minX, maxX);
			verts.push_back({Xx, minY});
		} else if (topRightTest(yTop, tx)) {
			ll Xx = searchRight(0, yTop, minX, maxX);
			verts.push_back({Xx, yTop});
		} else if (topLeftTest(yTop, tx)) {
			ll Xx = searchLeft(0, yTop, minX, maxX);
			verts.push_back({Xx, yTop});
		} else if (botRightTest(yBot, bx)) {
			ll Xx = searchRight(1, yBot, minX, maxX);
			verts.push_back({Xx, yBot});
		} else {
			ll Xx = searchLeft(1, yBot, minX, maxX);
			verts.push_back({Xx, yBot});
		}
	}
	__int128 cr = (__int128)(verts[1].first - verts[0].first) * (verts[2].second - verts[0].second)
	            - (__int128)(verts[1].second - verts[0].second) * (verts[2].first - verts[0].first);
	if (cr < 0) cr = -cr;
	ll R = (ll)cr;
	cout << "A " << R << "\n" << flush;
	return 0;
}
