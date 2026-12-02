// NP2324 - Daily Check-in
// A challenge (l, r, v) pays v iff every day of [l, r] is a run
// day. Compress the timeline at all l_i and r_i + 1 boundaries:
// inside an elementary segment no challenge starts or ends, so
// an optimal schedule runs each segment fully or not at all
// (resting a partially run segment loses no reward, saves cost
// and cannot break the k-consecutive rule). DP over segments:
// G[t] = best profit on the first t segments. A block of
// consecutive fully-run segments (s..e) with total length <= k
// collects every challenge contained in it:
//   value = G[s-2] + W(s, e) - d * (prefLen[e] - prefLen[s-1]),
// where W(s, e) = sum of v_i over challenges with L_i >= s and
// R_i <= e. Sweeping e, a lazy segment tree over s keeps
// base(s) + W(s, e); challenges ending at e add v_i to all
// s <= L_i. Segments longer than k are forced rest days and
// deactivate every block start up to them.
#include <bits/stdc++.h>
using namespace std;
const long long NEG = -(1LL << 62);

struct SegTree {
	int n;
	vector<long long> mx, add;
	vector<char> hasAssign;
	vector<long long> assignVal;
	SegTree(int n = 0) { init(n); }
	void init(int n_) {
		n = n_;
		mx.assign(4 * n + 4, NEG);
		add.assign(4 * n + 4, 0);
		hasAssign.assign(4 * n + 4, 0);
		assignVal.assign(4 * n + 4, NEG);
	}
	void applyAssign(int v, long long val) {
		mx[v] = val; hasAssign[v] = 1; assignVal[v] = val; add[v] = 0;
	}
	void applyAdd(int v, long long val) {
		mx[v] += val; add[v] += val;
	}
	void push(int v) {
		if (hasAssign[v]) {
			applyAssign(2 * v, assignVal[v]);
			applyAssign(2 * v + 1, assignVal[v]);
			hasAssign[v] = 0;
		}
		if (add[v] != 0) {
			applyAdd(2 * v, add[v]);
			applyAdd(2 * v + 1, add[v]);
			add[v] = 0;
		}
	}
	void rangeAdd(int v, int l, int r, int ql, int qr, long long val) {
		if (qr < l || r < ql) return;
		if (ql <= l && r <= qr) { applyAdd(v, val); return; }
		push(v);
		int m = (l + r) / 2;
		rangeAdd(2 * v, l, m, ql, qr, val);
		rangeAdd(2 * v + 1, m + 1, r, ql, qr, val);
		mx[v] = max(mx[2 * v], mx[2 * v + 1]);
	}
	void rangeAdd(int l, int r, long long val) {
		if (l > r) return;
		rangeAdd(1, 1, n, l, r, val);
	}
	void rangeAssign(int v, int l, int r, int ql, int qr, long long val) {
		if (qr < l || r < ql) return;
		if (ql <= l && r <= qr) { applyAssign(v, val); return; }
		push(v);
		int m = (l + r) / 2;
		rangeAssign(2 * v, l, m, ql, qr, val);
		rangeAssign(2 * v + 1, m + 1, r, ql, qr, val);
		mx[v] = max(mx[2 * v], mx[2 * v + 1]);
	}
	void rangeAssign(int l, int r, long long val) {
		if (l > r) return;
		rangeAssign(1, 1, n, l, r, val);
	}
	void pointSet(int v, int l, int r, int idx, long long val) {
		if (l == r) { mx[v] = val; add[v] = 0; hasAssign[v] = 0; return; }
		push(v);
		int m = (l + r) / 2;
		if (idx <= m) pointSet(2 * v, l, m, idx, val);
		else pointSet(2 * v + 1, m + 1, r, idx, val);
		mx[v] = max(mx[2 * v], mx[2 * v + 1]);
	}
	void pointSet(int idx, long long val) { pointSet(1, 1, n, idx, val); }
	long long rangeMax(int v, int l, int r, int ql, int qr) {
		if (qr < l || r < ql) return NEG;
		if (ql <= l && r <= qr) return mx[v];
		push(v);
		int m = (l + r) / 2;
		return max(rangeMax(2 * v, l, m, ql, qr),
		           rangeMax(2 * v + 1, m + 1, r, ql, qr));
	}
	long long rangeMax(int l, int r) {
		if (l > r) return NEG;
		return rangeMax(1, 1, n, l, r);
	}
};

static long long solveCase(long long n, long long k, long long d,
                           vector<array<long long, 3>> ch) {
	// ch entries: (x, y, v) -> l = x - y + 1, r = x
	int m = (int)ch.size();
	vector<long long> coords;
	coords.reserve(2 * m + 2);
	coords.push_back(1);
	coords.push_back(n + 1);
	vector<long long> L(m), R(m), V(m);
	for (int i = 0; i < m; i++) {
		long long l = ch[i][0] - ch[i][1] + 1, r = ch[i][0];
		L[i] = l; R[i] = r; V[i] = ch[i][2];
		coords.push_back(l);
		if (r + 1 <= n) coords.push_back(r + 1);
		else coords.push_back(n + 1);
	}
	sort(coords.begin(), coords.end());
	coords.erase(unique(coords.begin(), coords.end()), coords.end());
	int S = (int)coords.size() - 1; // number of segments
	if (S <= 0) return 0;
	vector<long long> segLen(S + 1), pref(S + 1, 0);
	for (int t = 1; t <= S; t++) {
		segLen[t] = coords[t] - coords[t - 1];
		pref[t] = pref[t - 1] + segLen[t];
	}
	vector<vector<pair<int, long long>>> endAt(S + 2);
	for (int i = 0; i < m; i++) {
		int li = int(lower_bound(coords.begin(), coords.end(), L[i]) - coords.begin()) + 1;
		int ri = int(lower_bound(coords.begin(), coords.end(), R[i] + 1) - coords.begin());
		// segment indices: li .. ri (1-based); ri = index of coord R+1
		endAt[ri].push_back({li, V[i]});
	}
	vector<long long> G(S + 1, 0);
	SegTree st(S + 2);
	for (int e = 1; e <= S; e++) {
		if (segLen[e] > k) {
			G[e] = G[e - 1];
			st.rangeAssign(1, e, NEG);
			continue;
		}
		long long base = (e == 1 ? 0 : G[e - 2]) + d * pref[e - 1];
		st.pointSet(e, base);
		for (auto& pr : endAt[e]) st.rangeAdd(1, pr.first, pr.second);
		// smallest s with pref[e] - pref[s-1] <= k
		long long need = pref[e] - k;
		int slo = int(lower_bound(pref.begin(), pref.end(), need) - pref.begin()) + 1;
		if (slo < 1) slo = 1;
		long long best = st.rangeMax(slo, e);
		G[e] = G[e - 1];
		if (best != NEG) G[e] = max(G[e], best - d * pref[e]);
	}
	return G[S];
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!freopen("run.in", "r", stdin)) return 0;
	freopen("run.out", "w", stdout);
	int c, t;
	if (!(cin >> c >> t)) return 0;
	for (int tc = 0; tc < t; tc++) {
		long long n, k, d;
		int m;
		cin >> n >> m >> k >> d;
		vector<array<long long, 3>> ch(m);
		for (int i = 0; i < m; i++) cin >> ch[i][0] >> ch[i][1] >> ch[i][2];
		cout << solveCase(n, k, d, ch) << "\n";
	}
	return 0;
}
