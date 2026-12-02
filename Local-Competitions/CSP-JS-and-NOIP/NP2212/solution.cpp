// NP2212 - Strategy Game
// The answer for a query is max_x min_y A_x * B_y.
// For fixed x, min over y in [l2, r2] is A_x * Bmin when
// A_x > 0, A_x * Bmax when A_x < 0, and 0 when A_x = 0,
// where Bmin / Bmax are the range extremes of B. As a
// function of a = A_x this is linear on each side of 0, so
// over x in [l1, r1] the maximum is attained at one of:
// the range minimum of A, the range maximum of A, the
// smallest positive A in range, the largest negative A in
// range, or 0 if some A_x = 0. A segment tree over A
// maintains exactly these five values per interval; B's
// range extremes come from sparse tables.
#include <bits/stdc++.h>
using namespace std;

struct Info {
	long long mn, mx;
	long long mnPos;  // smallest value > 0, INF if none
	long long mxNeg;  // largest value < 0, -INF if none
	bool hasZero;
};
const long long INFLL = (long long)4e18;

static Info mergeInfo(const Info& a, const Info& b) {
	Info r;
	r.mn = min(a.mn, b.mn);
	r.mx = max(a.mx, b.mx);
	r.mnPos = min(a.mnPos, b.mnPos);
	r.mxNeg = max(a.mxNeg, b.mxNeg);
	r.hasZero = a.hasZero || b.hasZero;
	return r;
}
static Info leafInfo(long long v) {
	Info r;
	r.mn = r.mx = v;
	r.mnPos = v > 0 ? v : INFLL;
	r.mxNeg = v < 0 ? v : -INFLL;
	r.hasZero = v == 0;
	return r;
}

struct SegTree {
	int n;
	vector<Info> t;
	SegTree(const vector<long long>& a) {
		n = (int)a.size() - 1; // a is 1-indexed
		t.assign(4 * n + 4, {INFLL, -INFLL, INFLL, -INFLL, false});
		build(1, 1, n, a);
	}
	void build(int v, int l, int r, const vector<long long>& a) {
		if (l == r) { t[v] = leafInfo(a[l]); return; }
		int m = (l + r) / 2;
		build(2 * v, l, m, a); build(2 * v + 1, m + 1, r, a);
		t[v] = mergeInfo(t[2 * v], t[2 * v + 1]);
	}
	Info query(int v, int l, int r, int ql, int qr) {
		if (ql <= l && r <= qr) return t[v];
		int m = (l + r) / 2;
		if (qr <= m) return query(2 * v, l, m, ql, qr);
		if (ql > m) return query(2 * v + 1, m + 1, r, ql, qr);
		return mergeInfo(query(2 * v, l, m, ql, qr), query(2 * v + 1, m + 1, r, ql, qr));
	}
	Info query(int l, int r) { return query(1, 1, n, l, r); }
};

struct SparseMinMax {
	int n, LOG;
	vector<vector<long long>> mn, mx;
	vector<int> lg;
	SparseMinMax(const vector<long long>& a) {
		n = (int)a.size() - 1;
		LOG = 1;
		while ((1 << LOG) <= n) LOG++;
		mn.assign(LOG, vector<long long>(n + 1));
		mx.assign(LOG, vector<long long>(n + 1));
		lg.assign(n + 1, 0);
		for (int i = 2; i <= n; i++) lg[i] = lg[i / 2] + 1;
		for (int i = 1; i <= n; i++) mn[0][i] = mx[0][i] = a[i];
		for (int j = 1; j < LOG; j++)
			for (int i = 1; i + (1 << j) - 1 <= n; i++) {
				mn[j][i] = min(mn[j - 1][i], mn[j - 1][i + (1 << (j - 1))]);
				mx[j][i] = max(mx[j - 1][i], mx[j - 1][i + (1 << (j - 1))]);
			}
	}
	pair<long long, long long> query(int l, int r) const {
		int j = lg[r - l + 1];
		return {min(mn[j][l], mn[j][r - (1 << j) + 1]),
		        max(mx[j][l], mx[j][r - (1 << j) + 1])};
	}
};

static long long g(long long a, long long bMin, long long bMax) {
	if (a > 0) return a * bMin;
	if (a < 0) return a * bMax;
	return 0;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!freopen("game.in", "r", stdin)) return 0;
	freopen("game.out", "w", stdout);
	int n, m, q;
	if (!(cin >> n >> m >> q)) return 0;
	vector<long long> A(n + 1), B(m + 1);
	for (int i = 1; i <= n; i++) cin >> A[i];
	for (int i = 1; i <= m; i++) cin >> B[i];
	SegTree segA(A);
	SparseMinMax spB(B);
	for (int i = 0; i < q; i++) {
		int l1, r1, l2, r2;
		cin >> l1 >> r1 >> l2 >> r2;
		Info in = segA.query(l1, r1);
		auto [bMin, bMax] = spB.query(l2, r2);
		long long ans = LLONG_MIN;
		ans = max(ans, g(in.mn, bMin, bMax));
		ans = max(ans, g(in.mx, bMin, bMax));
		if (in.mnPos != INFLL) ans = max(ans, g(in.mnPos, bMin, bMax));
		if (in.mxNeg != -INFLL) ans = max(ans, g(in.mxNeg, bMin, bMax));
		if (in.hasZero) ans = max(ans, 0LL);
		cout << ans << '\n';
	}
	return 0;
}
