// T111 Mars Exploration
// For a threshold K: S = number of connected components of the grid graph
// using edges with |height difference| <= K; L = max over components of
// the component's MST weight (fuel to visit a component: first traversal
// of an edge costs its height difference, revisits are free, so the
// cheapest exploration of a component costs its MST weight).
// Offline sweep: add edges in Kruskal order while answering queries in
// increasing K. A DSU maintains component count and each component's MST
// weight (Kruskal order => MST(union) = MST(A) + MST(B) + w). The global
// max MST weight is non-decreasing as K grows, so a running max suffices.
#include <bits/stdc++.h>
using namespace std;

struct DSU {
	vector<int> p, sz;
	vector<long long> mst;
	DSU(int n = 0) { init(n); }
	void init(int n) {
		p.resize(n);
		sz.assign(n, 1);
		mst.assign(n, 0);
		iota(p.begin(), p.end(), 0);
	}
	int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
	// returns true if merged
	bool unite(int a, int b, long long w, long long &newMst) {
		a = find(a); b = find(b);
		if (a == b) return false;
		if (sz[a] < sz[b]) swap(a, b);
		p[b] = a;
		sz[a] += sz[b];
		mst[a] += mst[b] + w;
		newMst = mst[a];
		return true;
	}
};

struct Edge { int w, u, v; };
struct Query { int k, idx; };

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int N, Q;
	if (!(cin >> N >> Q)) return 0;
	vector<int> H(N * N);
	for (int i = 0; i < N; i++)
		for (int j = 0; j < N; j++) cin >> H[i * N + j];
	vector<Query> qs(Q);
	for (int i = 0; i < Q; i++) { cin >> qs[i].k; qs[i].idx = i; }

	vector<Edge> edges;
	edges.reserve(2 * N * (N - 1));
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			int id = i * N + j;
			if (i + 1 < N) edges.push_back({abs(H[id] - H[id + N]), id, id + N});
			if (j + 1 < N) edges.push_back({abs(H[id] - H[id + 1]), id, id + 1});
		}
	}
	sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b) { return a.w < b.w; });
	sort(qs.begin(), qs.end(), [](const Query &a, const Query &b) { return a.k < b.k; });

	DSU dsu(N * N);
	long long components = (long long)N * N;
	long long curMax = 0;
	vector<pair<long long, long long>> ans(Q);
	size_t e = 0;
	for (auto &q : qs) {
		while (e < edges.size() && edges[e].w <= q.k) {
			long long nm;
			if (dsu.unite(edges[e].u, edges[e].v, edges[e].w, nm)) {
				components--;
				if (nm > curMax) curMax = nm;
			}
			e++;
		}
		ans[q.idx] = {components, curMax};
	}
	for (auto &a : ans) cout << a.first << ' ' << a.second << '\n';
	return 0;
}
