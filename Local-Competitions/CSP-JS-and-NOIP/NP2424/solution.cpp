// NP2424 樹上查詢 (query)
// Lemma: dep(LCA*(l, r)) = min over i in [l, r-1] of
// dep(LCA(i, i+1)) (for r > l), because the LCA of a set
// is the LCA of its DFS-order extremes and the minimum
// over all pairs is attained at a label-consecutive pair.
// With w_i = dep(LCA(i, i+1)), a query (l, r, k) becomes:
// k = 1 -> max dep on [l, r] (sparse table);
// k >= 2 -> max, over subarrays of w[l..r-1] of length
// >= k-1, of the subarray minimum. The latter is answered
// for all queries by parallel binary search over the
// answer value: feasibility of a threshold d is "the
// longest run of w_i >= d inside [l, r-1] is >= k-1",
// maintained with an interval set + segment tree while
// sweeping d downwards.
#include <bits/stdc++.h>
using namespace std;

struct SegMax {
	int n; // power of two
	vector<int> t;
	SegMax() {}
	SegMax(int sz) { init(sz); }
	void init(int sz) { n = 1; while (n < sz) n <<= 1; t.assign(2 * n, 0); }
	void set(int pos, int val) { // 0-indexed
		int p = pos + n;
		t[p] = val;
		for (p >>= 1; p; p >>= 1) t[p] = max(t[p << 1], t[p << 1 | 1]);
	}
	int query(int l, int r) const { // inclusive, 0-indexed; 0 if l > r
		if (l > r) return 0;
		l += n; r += n;
		int res = 0;
		while (l <= r) {
			if (l & 1) res = max(res, t[l++]);
			if (!(r & 1)) res = max(res, t[r--]);
			l >>= 1; r >>= 1;
		}
		return res;
	}
};

int main() {
	if (!freopen("query.in", "r", stdin)) return 0;
	if (!freopen("query.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	if (!(cin >> n)) return 0;
	vector<vector<int>> adj(n + 1);
	for (int i = 0; i < n - 1; i++) {
		int u, v; cin >> u >> v;
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	const int LOG = 20;
	vector<array<int, 20>> up(n + 1);
	vector<int> dep(n + 1, 0), parent(n + 1, 0);
	// iterative DFS
	vector<int> stack = {1};
	parent[1] = 1;
	dep[1] = 1;
	up[1].fill(1);
	vector<int> order;
	order.reserve(n);
	while (!stack.empty()) {
		int u = stack.back(); stack.pop_back();
		order.push_back(u);
		for (int w : adj[u]) if (w != parent[u]) {
			parent[w] = u;
			dep[w] = dep[u] + 1;
			up[w][0] = u;
			for (int j = 1; j < LOG; j++) up[w][j] = up[ up[w][j - 1] ][j - 1];
			stack.push_back(w);
		}
	}
	auto lca = [&](int a, int b) {
		if (dep[a] < dep[b]) swap(a, b);
		int diff = dep[a] - dep[b];
		for (int j = 0; j < LOG; j++) if (diff >> j & 1) a = up[a][j];
		if (a == b) return a;
		for (int j = LOG - 1; j >= 0; j--) if (up[a][j] != up[b][j]) { a = up[a][j]; b = up[b][j]; }
		return parent[a];
	};
	// sparse table for RMQ max dep
	vector<int> lg(n + 1);
	lg[1] = 0;
	for (int i = 2; i <= n; i++) lg[i] = lg[i / 2] + 1;
	int K = lg[n] + 1;
	vector<vector<int>> st(K, vector<int>(n + 1, 0));
	for (int i = 1; i <= n; i++) st[0][i] = dep[i];
	for (int j = 1; j < K; j++)
		for (int i = 1; i + (1 << j) - 1 <= n; i++)
			st[j][i] = max(st[j - 1][i], st[j - 1][i + (1 << (j - 1))]);
	auto rangeMaxDep = [&](int l, int r) {
		int j = lg[r - l + 1];
		return max(st[j][l], st[j][r - (1 << j) + 1]);
	};
	// w_i for i = 1..n-1
	vector<int> w(max(0, n - 1) + 2, 0);
	for (int i = 1; i <= n - 1; i++) w[i] = dep[lca(i, i + 1)];
	int q;
	cin >> q;
	struct Query { int l, r, k; };
	vector<Query> queries(q);
	for (int i = 0; i < q; i++) cin >> queries[i].l >> queries[i].r >> queries[i].k;
	vector<int> ans(q, 0);
	struct Q2 { int L, R, need, idx, lo, hi; };
	vector<Q2> q2;
	vector<int> vals;
	if (n >= 2) {
		vals.assign(w.begin() + 1, w.begin() + n);
		sort(vals.begin(), vals.end());
		vals.erase(unique(vals.begin(), vals.end()), vals.end());
	}
	for (int i = 0; i < q; i++) {
		int l = queries[i].l, r = queries[i].r, k = queries[i].k;
		if (k == 1) ans[i] = rangeMaxDep(l, r);
		else q2.push_back({l, r - 1, k - 1, i, 0, (int)vals.size() - 1});
	}
	if (!q2.empty()) {
		// positions sorted by w descending
		vector<int> pos(n - 1);
		iota(pos.begin(), pos.end(), 1);
		sort(pos.begin(), pos.end(), [&](int a, int b) { return w[a] > w[b]; });
		vector<Q2*> active;
		vector<vector<Q2*>> buckets(vals.size());
		SegMax seg;
		map<int, int> runs; // start -> end, 1-indexed positions in w
		auto activate = [&](int x) {
			int start = x, finish = x;
			auto itR = runs.find(x + 1);
			if (itR != runs.end()) { finish = itR->second; seg.set(x + 1 - 1, 0); runs.erase(itR); }
			auto it = runs.upper_bound(x);
			if (it != runs.begin()) {
				auto itL = prev(it);
				if (itL->second == x - 1) { start = itL->first; seg.set(start - 1, 0); runs.erase(itL); }
			}
			runs[start] = finish;
			seg.set(start - 1, finish - start + 1);
			seg.set(x - 1, start == x ? finish - start + 1 : 0);
		};
		auto maxRun = [&](int L, int R) {
			int cand = 0;
			auto it = runs.upper_bound(L);
			if (it != runs.begin()) {
				auto itL = prev(it);
				if (itL->first <= L && L <= itL->second) cand = max(cand, min(itL->second, R) - L + 1);
			}
			int crossStart = -1;
			it = runs.upper_bound(R);
			if (it != runs.begin()) {
				auto itR = prev(it);
				if (itR->first <= R && R <= itR->second && itR->first > L) {
					crossStart = itR->first;
					cand = max(cand, R - itR->first + 1);
				}
			}
			if (crossStart == -1) cand = max(cand, seg.query(L + 1 - 1, R - 1));
			else {
				cand = max(cand, seg.query(L + 1 - 1, crossStart - 1 - 1));
				cand = max(cand, seg.query(crossStart + 1 - 1, R - 1));
			}
			return cand;
		};
		while (true) {
			active.clear();
			for (auto& qq : q2) if (qq.lo < qq.hi) active.push_back(&qq);
			if (active.empty()) break;
			for (auto& b : buckets) b.clear();
			for (Q2* qq : active) {
				int mid = (qq->lo + qq->hi + 1) / 2;
				buckets[mid].push_back(qq);
			}
			runs.clear();
			seg.init(max(1, n - 1));
			size_t p = 0;
			for (int mid = (int)vals.size() - 1; mid >= 0; mid--) {
				if (buckets[mid].empty()) continue;
				int thr = vals[mid];
				while (p < pos.size() && w[pos[p]] >= thr) { activate(pos[p]); p++; }
				for (Q2* qq : buckets[mid]) {
					int got = maxRun(qq->L, qq->R);
					if (got >= qq->need) qq->lo = mid;
					else qq->hi = mid - 1;
				}
			}
		}
		for (auto& qq : q2) ans[qq.idx] = vals[qq.lo];
	}
	for (int i = 0; i < q; i++) cout << ans[i] << "\n";
	return 0;
}