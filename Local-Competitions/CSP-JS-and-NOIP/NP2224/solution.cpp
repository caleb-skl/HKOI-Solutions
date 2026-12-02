// NP2224 - Match
// For each query [l, r]: sum over all subarrays [p, q]
// inside [l, r] of (max a on [p, q]) * (max b on [p, q]),
// modulo 2^64 (all arithmetic in uint64_t, wrapping).
// a and b are permutations of 1..n; n, Q <= 2.5e5.
//
// Divide and conquer on the array. Subarrays with
// p < q are counted at the node whose midpoint they
// cross; single-element subarrays come from a prefix
// sum of a_i * b_i. At a node [L, R] with midpoint mid,
// the maxima from mid outwards are step functions, so
// both sides compress into O(length) segments. For
// crossing queries, sweep the left segments from mid
// leftwards while a lazy segment tree over the right
// side maintains acc[q] = sum over swept segments of
// cnt * max(X, RA[q]) * max(Y, RB[q]); RA/RB are the
// maxima on [mid+1, q]. The product splits into at most
// three q-intervals with forms const, Y*RA, X*RB, RA*RB,
// so range-add / prefix-sum with four lazy channels
// suffices. A query is answered when the sweep reaches
// its l: full segments from the segment tree plus its
// own partial segment via static right-side prefix sums
// (region split by the thresholds where U exceeds X and
// V exceeds Y). Crossing queries also spawn the two
// edge-aligned subqueries [l, mid] and [mid+1, r]; a
// subquery equal to a whole child segment is answered
// from precomputed segment totals Tot[node] (built
// bottom-up, using the same segment machinery for the
// crossing part).
#include <bits/stdc++.h>
using namespace std;
using u64 = uint64_t;

int n, Q;
vector<u64> A, B, prefAB, ans;
vector<u64> Tot;

struct Seg {
	int lo, hi;
	u64 x, y; // max a, max b on the segment (from mid)
};

struct SegInfo {
	vector<Seg> Ls, Rs;
	vector<u64> Uarr, Varr, LoArr;
	vector<u64> PC, PU, PV, PUV; // prefix sums over Rs
};

SegInfo buildSegs(int L, int mid, int R) {
	SegInfo si;
	// left segments, closest to mid first
	{
		u64 cA = 0, cB = 0;
		int segHi = mid;
		for (int p = mid; p >= L; p--) {
			u64 nA = max(cA, A[p]), nB = max(cB, B[p]);
			if ((nA != cA || nB != cB) && p < mid) {
				si.Ls.push_back({p + 1, segHi, cA, cB});
				segHi = p;
			}
			cA = nA; cB = nB;
		}
		si.Ls.push_back({L, segHi, cA, cB});
	}
	// right segments, closest to mid first
	{
		u64 cA = 0, cB = 0;
		int segLo = mid + 1;
		for (int q = mid + 1; q <= R; q++) {
			u64 nA = max(cA, A[q]), nB = max(cB, B[q]);
			if ((nA != cA || nB != cB) && q > mid + 1) {
				si.Rs.push_back({segLo, q - 1, cA, cB});
				segLo = q;
			}
			cA = nA; cB = nB;
		}
		si.Rs.push_back({segLo, R, cA, cB});
	}
	int t = (int)si.Rs.size();
	si.Uarr.resize(t); si.Varr.resize(t); si.LoArr.resize(t);
	si.PC.assign(t + 1, 0); si.PU.assign(t + 1, 0);
	si.PV.assign(t + 1, 0); si.PUV.assign(t + 1, 0);
	for (int j = 0; j < t; j++) {
		u64 cnt = (u64)(si.Rs[j].hi - si.Rs[j].lo + 1);
		si.Uarr[j] = si.Rs[j].x;
		si.Varr[j] = si.Rs[j].y;
		si.LoArr[j] = si.Rs[j].lo;
		si.PC[j + 1] = si.PC[j] + cnt;
		si.PU[j + 1] = si.PU[j] + cnt * si.Rs[j].x;
		si.PV[j + 1] = si.PV[j] + cnt * si.Rs[j].y;
		si.PUV[j + 1] = si.PUV[j] + cnt * si.Rs[j].x * si.Rs[j].y;
	}
	return si;
}

// G(X, Y, r): sum over q in [mid+1, r] of
// max(X, RA[q]) * max(Y, RB[q]) using right segments.
u64 Gfun(const SegInfo& si, u64 X, u64 Y, int r) {
	int t = (int)si.Rs.size();
	int J = (int)(upper_bound(si.LoArr.begin(), si.LoArr.end(), r) - si.LoArr.begin()) - 1;
	int j1 = (int)(upper_bound(si.Uarr.begin(), si.Uarr.end(), X) - si.Uarr.begin());
	int j2 = (int)(upper_bound(si.Varr.begin(), si.Varr.end(), Y) - si.Varr.begin());
	u64 sum = 0;
	int hiA = min({J, j1, j2});
	if (hiA > 0) sum += X * Y * si.PC[hiA];
	int lo2 = j1, hi2 = min(J, j2);
	if (lo2 < hi2) sum += Y * (si.PU[hi2] - si.PU[lo2]);
	int lo3 = j2, hi3 = min(J, j1);
	if (lo3 < hi3) sum += X * (si.PV[hi3] - si.PV[lo3]);
	int lo4 = max(j1, j2);
	if (lo4 < J) sum += si.PUV[J] - si.PUV[lo4];
	// partial segment J
	u64 cntP = (u64)(r - si.Rs[J].lo + 1);
	sum += cntP * max(X, si.Rs[J].x) * max(Y, si.Rs[J].y);
	return sum;
}

u64 crossTotal(int L, int mid, int R) {
	SegInfo si = buildSegs(L, mid, R);
	u64 total = 0;
	for (auto& sg : si.Ls) {
		u64 cnt = (u64)(sg.hi - sg.lo + 1);
		total += cnt * Gfun(si, sg.x, sg.y, R);
	}
	return total;
}

void buildTot(int node, int L, int R) {
	if (L == R) { Tot[node] = A[L] * B[L]; return; }
	int mid = (L + R) >> 1;
	buildTot(node << 1, L, mid);
	buildTot(node << 1 | 1, mid + 1, R);
	Tot[node] = Tot[node << 1] + Tot[node << 1 | 1] + crossTotal(L, mid, R);
}

// lazy segment tree over q positions [0, len):
// static bases RA, RB; four lazy channels
struct SegTree {
	int len;
	vector<u64> sum, sA, sB, sAB;
	vector<u64> lz0, lz1, lz2, lz3;
	SegTree() {}
	SegTree(const vector<u64>& RA, const vector<u64>& RB) { init(RA, RB); }
	void init(const vector<u64>& RA, const vector<u64>& RB) {
		len = (int)RA.size();
		sum.assign(4 * len, 0);
		sA.assign(4 * len, 0); sB.assign(4 * len, 0); sAB.assign(4 * len, 0);
		lz0.assign(4 * len, 0); lz1.assign(4 * len, 0);
		lz2.assign(4 * len, 0); lz3.assign(4 * len, 0);
		build(1, 0, len - 1, RA, RB);
	}
	void build(int node, int l, int r, const vector<u64>& RA, const vector<u64>& RB) {
		if (l == r) {
			sA[node] = RA[l]; sB[node] = RB[l]; sAB[node] = RA[l] * RB[l];
			return;
		}
		int mid = (l + r) >> 1;
		build(node << 1, l, mid, RA, RB);
		build(node << 1 | 1, mid + 1, r, RA, RB);
		sA[node] = sA[node << 1] + sA[node << 1 | 1];
		sB[node] = sB[node << 1] + sB[node << 1 | 1];
		sAB[node] = sAB[node << 1] + sAB[node << 1 | 1];
	}
	void apply(int node, int l, int r, u64 c0, u64 c1, u64 c2, u64 c3) {
		sum[node] += c0 * (u64)(r - l + 1) + c1 * sA[node] + c2 * sB[node] + c3 * sAB[node];
		lz0[node] += c0; lz1[node] += c1; lz2[node] += c2; lz3[node] += c3;
	}
	void push(int node, int l, int r) {
		if (l == r) return;
		int mid = (l + r) >> 1;
		apply(node << 1, l, mid, lz0[node], lz1[node], lz2[node], lz3[node]);
		apply(node << 1 | 1, mid + 1, r, lz0[node], lz1[node], lz2[node], lz3[node]);
		lz0[node] = lz1[node] = lz2[node] = lz3[node] = 0;
	}
	void add(int node, int l, int r, int ql, int qr, u64 c0, u64 c1, u64 c2, u64 c3) {
		if (qr < l || r < ql) return;
		if (ql <= l && r <= qr) { apply(node, l, r, c0, c1, c2, c3); return; }
		push(node, l, r);
		int mid = (l + r) >> 1;
		add(node << 1, l, mid, ql, qr, c0, c1, c2, c3);
		add(node << 1 | 1, mid + 1, r, ql, qr, c0, c1, c2, c3);
		sum[node] = sum[node << 1] + sum[node << 1 | 1];
	}
	void add(int l, int r, u64 c0, u64 c1, u64 c2, u64 c3) {
		if (l > r || len == 0) return;
		add(1, 0, len - 1, l, r, c0, c1, c2, c3);
	}
	u64 query(int node, int l, int r, int ql, int qr) {
		if (qr < l || r < ql) return 0;
		if (ql <= l && r <= qr) return sum[node];
		push(node, l, r);
		int mid = (l + r) >> 1;
		return query(node << 1, l, mid, ql, qr) + query(node << 1 | 1, mid + 1, r, ql, qr);
	}
	u64 prefixSum(int rIdx) { // sum over [0, rIdx]
		if (rIdx < 0) return 0;
		return query(1, 0, len - 1, 0, rIdx);
	}
};

struct Query { int l, r, idx; };

void processCross(int L, int mid, int R, vector<Query>& qs) {
	if (qs.empty()) return;
	SegInfo si = buildSegs(L, mid, R);
	int t = (int)si.Rs.size();
	// per-q RA / RB
	int lenR = R - mid;
	vector<u64> RA(lenR), RB(lenR);
	for (int j = 0; j < t; j++)
		for (int q = si.Rs[j].lo; q <= si.Rs[j].hi; q++) {
			RA[q - (mid + 1)] = si.Rs[j].x;
			RB[q - (mid + 1)] = si.Rs[j].y;
		}
	SegTree st(RA, RB);
	sort(qs.begin(), qs.end(), [](const Query& a, const Query& b) { return a.l > b.l; });
	size_t ptr = 0;
	int s = (int)si.Ls.size();
	for (auto& qu : qs) {
		while (ptr < (size_t)s && si.Ls[ptr].lo > qu.l) {
			// add segment ptr fully
			auto& sg = si.Ls[ptr];
			u64 cnt = (u64)(sg.hi - sg.lo + 1);
			u64 X = sg.x, Y = sg.y;
			int j1 = (int)(upper_bound(si.Uarr.begin(), si.Uarr.end(), X) - si.Uarr.begin());
			int j2 = (int)(upper_bound(si.Varr.begin(), si.Varr.end(), Y) - si.Varr.begin());
			int q1 = (j1 < t) ? si.Rs[j1].lo : R + 1;
			int q2 = (j2 < t) ? si.Rs[j2].lo : R + 1;
			int lo = mid + 1;
			int m1 = min(q1, q2);
			if (lo <= m1 - 1) st.add(lo - (mid + 1), m1 - 1 - (mid + 1), cnt * X * Y, 0, 0, 0);
			if (q1 < q2) st.add(q1 - (mid + 1), q2 - 1 - (mid + 1), 0, cnt * Y, 0, 0);
			else if (q2 < q1) st.add(q2 - (mid + 1), q1 - 1 - (mid + 1), 0, 0, cnt * X, 0);
			int m2 = max(q1, q2);
			if (m2 <= R) st.add(m2 - (mid + 1), R - (mid + 1), 0, 0, 0, cnt);
			ptr++;
		}
		// partial segment = si.Ls[ptr]
		auto& sg = si.Ls[ptr];
		u64 part = (u64)(sg.hi - qu.l + 1);
		ans[qu.idx] += st.prefixSum(qu.r - (mid + 1)) + part * Gfun(si, sg.x, sg.y, qu.r);
	}
}

void solve(int node, int L, int R, vector<Query> qs) {
	if (qs.empty()) return;
	vector<Query> rest;
	rest.reserve(qs.size());
	for (auto& qu : qs) {
		if (qu.l == L && qu.r == R) ans[qu.idx] += Tot[node];
		else rest.push_back(qu);
	}
	if (rest.empty() || L == R) return;
	int mid = (L + R) >> 1;
	vector<Query> leftQ, rightQ, crossQ;
	for (auto& qu : rest) {
		if (qu.r <= mid) leftQ.push_back(qu);
		else if (qu.l > mid) rightQ.push_back(qu);
		else crossQ.push_back(qu);
	}
	processCross(L, mid, R, crossQ);
	for (auto& qu : crossQ) {
		leftQ.push_back({qu.l, mid, qu.idx});
		rightQ.push_back({mid + 1, qu.r, qu.idx});
	}
	solve(node << 1, L, mid, std::move(leftQ));
	solve(node << 1 | 1, mid + 1, R, std::move(rightQ));
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!freopen("match.in", "r", stdin)) return 0;
	freopen("match.out", "w", stdout);
	long long T;
	if (!(cin >> T >> n)) return 0;
	A.assign(n + 2, 0);
	B.assign(n + 2, 0);
	for (int i = 1; i <= n; i++) { long long x; cin >> x; A[i] = (u64)x; }
	for (int i = 1; i <= n; i++) { long long x; cin >> x; B[i] = (u64)x; }
	prefAB.assign(n + 1, 0);
	for (int i = 1; i <= n; i++) prefAB[i] = prefAB[i - 1] + A[i] * B[i];
	cin >> Q;
	vector<Query> queries;
	queries.reserve(Q);
	ans.assign(Q, 0);
	for (int i = 0; i < Q; i++) {
		int l, r;
		cin >> l >> r;
		queries.push_back({l, r, i});
	}
	Tot.assign(4 * n + 4, 0);
	buildTot(1, 1, n);
	solve(1, 1, n, std::move(queries));
	for (int i = 0; i < Q; i++) cout << ans[i] << "\n";
	return 0;
}
