// NP2512 道路修復 (road) - Variant B (the live, self-consistent
// version; see README about Variant A).
// Connect all cities at minimum cost: repair roads (u,v,w),
// urbanise towns (cost c_j) to use their edges a[j][i] to
// cities. k <= 10, so enumerate the set S of urbanised towns.
// Only edges of the roads-only MST can appear in an optimal
// solution: any other road is a maximum edge on the cycle it
// forms with MST roads (cycle property), and that cycle is
// present whatever towns are added. So: compute the road MST
// once, sort ALL candidate edges (MST road edges + every town
// edge) once, and for each subset S run Kruskal over that
// list, skipping edges of towns outside S, adding sum c_j.
#include <bits/stdc++.h>
using namespace std;
struct DSU {
	vector<int> p, r;
	DSU(int n = 0) { init(n); }
	void init(int n) { p.resize(n); r.assign(n, 0); iota(p.begin(), p.end(), 0); }
	int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
	bool unite(int a, int b) {
		a = find(a); b = find(b);
		if (a == b) return false;
		if (r[a] < r[b]) swap(a, b);
		p[b] = a;
		if (r[a] == r[b]) r[a]++;
		return true;
	}
};
struct Edge { long long w; int u, v; int town; }; // town = -1 for roads, else town index; u = city or n + town
int main() {
	if (!freopen("road.in", "r", stdin)) return 0;
	if (!freopen("road.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m, k;
	if (!(cin >> n >> m >> k)) return 0;
	vector<Edge> roads;
	roads.reserve(m);
	for (int i = 0; i < m; i++) {
		int u, v; long long w;
		cin >> u >> v >> w;
		roads.push_back({w, u - 1, v - 1, -1});
	}
	vector<long long> c(k);
	vector<vector<long long>> a(k, vector<long long>(n));
	for (int j = 0; j < k; j++) {
		cin >> c[j];
		for (int i = 0; i < n; i++) cin >> a[j][i];
	}
	if (n == 1) { cout << 0 << "\n"; return 0; }
	sort(roads.begin(), roads.end(), [](const Edge &x, const Edge &y) { return x.w < y.w; });
	DSU dsu(n);
	vector<Edge> all;
	for (auto &e : roads) if (dsu.unite(e.u, e.v)) all.push_back(e);
	for (int j = 0; j < k; j++)
		for (int i = 0; i < n; i++)
			all.push_back({a[j][i], n + j, i, j});
	sort(all.begin(), all.end(), [](const Edge &x, const Edge &y) { return x.w < y.w; });
	long long answer = LLONG_MAX;
	int subsets = 1 << k;
	DSU d2;
	for (int S = 0; S < subsets; S++) {
		long long cost = 0;
		for (int j = 0; j < k; j++) if (S >> j & 1) cost += c[j];
		d2.init(n + k);
		int need = n + __builtin_popcount((unsigned)S) - 1; // edges in the spanning tree
		int taken = 0;
		for (auto &e : all) {
			if (e.town >= 0 && !(S >> e.town & 1)) continue;
			if (d2.unite(e.u, e.v)) {
				cost += e.w;
				if (++taken == need) break;
			}
		}
		// the road graph is connected, so the tree always completes
		answer = min(answer, cost);
	}
	cout << answer << "\n";
	return 0;
}
