// J072 Little Stage: cover all hot spots with an "H": two
// parallel bars of equal odd length L >= 3, joined at their
// midpoints by a perpendicular connector. Minimise the union
// area 2L + (bar separation + 1) - 2, or output -1.
//
// For one orientation (bars run along the u axis, at columns
// v = y1 < y2, connector on row u = m), every point off the
// connector row must lie on a bar, so the points with u != m
// involve at most 2 distinct v values. A column whose points
// lie in >= 2 rows belongs to every such pair; a column in a
// single row m0 drops out only for m = m0. Counting single-row
// columns per row leaves only a few candidate rows m (plus the
// centred placement when all points lie in <= 2 columns), and
// each candidate is evaluated directly.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF64 = (ll)4e18;

static ll solveOrientation(vector<pair<ll, ll>> pts) {
	// pts: (u, v); dedupe
	sort(pts.begin(), pts.end());
	pts.erase(unique(pts.begin(), pts.end()), pts.end());
	// per-column data: sort by (v, u)
	vector<pair<ll, ll>> byV = pts;
	sort(byV.begin(), byV.end(), [](const pair<ll, ll>& a, const pair<ll, ll>& b) {
		return a.second != b.second ? a.second < b.second : a.first < b.first;
	});
	struct ColInfo { ll v, minU, maxU; int distinctU; };
	vector<ColInfo> cols;
	for (size_t i = 0; i < byV.size();) {
		size_t j = i;
		int distinct = 0;
		ll prevU = LLONG_MIN;
		while (j < byV.size() && byV[j].second == byV[i].second) {
			if (byV[j].first != prevU) { distinct++; prevU = byV[j].first; }
			j++;
		}
		cols.push_back({byV[i].second, byV[i].first, byV[j - 1].first, distinct});
		i = j;
	}
	unordered_map<ll, ColInfo> colMap;
	colMap.reserve(cols.size() * 2);
	for (auto& c : cols) colMap[c.v] = c;
	// per-row v extremes: sort by (u, v)
	vector<pair<ll, ll>> byU = pts;
	sort(byU.begin(), byU.end());
	unordered_map<ll, pair<ll, ll>> rowExt; // u -> (minV, maxV)
	rowExt.reserve(byU.size() * 2);
	for (size_t i = 0; i < byU.size();) {
		size_t j = i;
		ll mn = byU[i].second, mx = byU[i].second;
		while (j < byU.size() && byU[j].first == byU[i].first) {
			mn = min(mn, byU[j].second);
			mx = max(mx, byU[j].second);
			j++;
		}
		rowExt[byU[i].first] = {mn, mx};
		i = j;
	}
	vector<ll> multi;                       // columns in >= 2 rows
	vector<pair<ll, ll>> single;            // (column, its sole row)
	unordered_map<ll, int> cnt;             // row -> # single-row columns
	for (auto& c : cols) {
		if (c.distinctU >= 2) multi.push_back(c.v);
		else {
			single.push_back({c.v, c.minU});
			cnt[c.minU]++;
		}
	}
	if (multi.size() > 2) return INF64;
	ll totalSingle = (ll)single.size();
	ll answer = INF64;
	// Case (i): all points in <= 2 columns; centred connector.
	if ((ll)multi.size() + totalSingle <= 2) {
		vector<ll> S = multi;
		for (auto& p : single) S.push_back(p.first);
		if (S.size() == 2) {
			ll lo = min(colMap[S[0]].minU, colMap[S[1]].minU);
			ll hi = max(colMap[S[0]].maxU, colMap[S[1]].maxU);
			ll D = (hi - lo + 1) / 2; // ceil
			ll L = max(3LL, 2 * D + 1);
			answer = min(answer, 2 * L + llabs(S[1] - S[0]) - 1);
		} else if (S.size() == 1) {
			ll lo = colMap[S[0]].minU, hi = colMap[S[0]].maxU;
			ll D = (hi - lo + 1) / 2;
			ll L = max(3LL, 2 * D + 1);
			answer = min(answer, 2 * L); // free bar at distance 1
		}
	}
	// Case (ii): candidate connector rows with cnt >= 1 passing
	// the count filter |multi| + totalSingle - cnt[m] <= 2.
	for (auto& [m, cm] : cnt) {
		if ((ll)multi.size() + totalSingle - cm > 2) continue;
		// S_y = multi + single columns whose row != m
		vector<ll> Sy = multi;
		for (auto& p : single) if (p.second != m) Sy.push_back(p.first);
		auto [rowMinV, rowMaxV] = rowExt[m];
		if (Sy.size() == 2) {
			ll y1 = min(Sy[0], Sy[1]), y2 = max(Sy[0], Sy[1]);
			if (rowMinV < y1 || rowMaxV > y2) continue;
			ll D = 0;
			for (ll c : Sy) {
				D = max(D, max(m - colMap[c].minU, colMap[c].maxU - m));
			}
			ll L = max(3LL, 2 * D + 1);
			answer = min(answer, 2 * L + (y2 - y1) - 1);
		} else if (Sy.size() == 1) {
			ll a = Sy[0];
			if (rowMinV < a && rowMaxV > a) continue;
			ll span;
			if (rowMinV < a) span = a - rowMinV;
			else if (rowMaxV > a) span = rowMaxV - a;
			else span = 1;
			ll D = max(m - colMap[a].minU, colMap[a].maxU - m);
			ll L = max(3LL, 2 * D + 1);
			answer = min(answer, 2 * L + span - 1);
		} else if (Sy.empty()) {
			ll span = rowMaxV - rowMinV;
			answer = min(answer, span == 0 ? 6LL : 6 + span - 1);
		}
	}
	return answer;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<pair<ll, ll>> pts;
	pts.reserve(N);
	for (int i = 0; i < N; i++) {
		ll x, y;
		cin >> x >> y;
		pts.push_back({x, y});
	}
	ll a1 = solveOrientation(pts);
	vector<pair<ll, ll>> swapped;
	swapped.reserve(pts.size());
	for (auto& p : pts) swapped.push_back({p.second, p.first});
	ll a2 = solveOrientation(swapped);
	ll ans = min(a1, a2);
	if (ans == INF64) cout << -1 << "\n";
	else cout << ans << "\n";
	return 0;
}
