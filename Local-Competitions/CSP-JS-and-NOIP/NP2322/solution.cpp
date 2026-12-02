// NP2322 三值邏輯 (tribool)
// Simulate the statements symbolically: every variable
// always holds a constant or +- (an initial variable).
// The final form of x_i gives a constraint on the
// initial values: init_i = const, or init_i = +- init_j.
// Signed DSU components: a component with a T/F pin is
// fully determined (0 U); a component with a U pin or
// an odd negation cycle is forced all-U; a free
// component can be chosen T/F throughout (0 U).
#include <bits/stdc++.h>
using namespace std;
struct DSU {
	vector<int> p, r, xr; // xr: parity (negation count) to parent
	DSU(int n = 0) { init(n); }
	void init(int n) { p.resize(n + 1); r.assign(n + 1, 0); xr.assign(n + 1, 0); iota(p.begin(), p.end(), 0); }
	pair<int, int> find(int x) {
		if (p[x] == x) return {x, 0};
		auto res = find(p[x]);
		p[x] = res.first;
		xr[x] ^= res.second;
		return {p[x], xr[x]};
	}
	// enforce val[a] = val[b] XOR w; returns false if contradictory
	bool unite(int a, int b, int w) {
		auto ra = find(a), rb = find(b);
		int pa = ra.second, pb = rb.second;
		if (ra.first == rb.first) return ((pa ^ pb) == w);
		int rootA = ra.first, rootB = rb.first;
		if (r[rootA] < r[rootB]) {
			p[rootA] = rootB;
			xr[rootA] = pa ^ pb ^ w;
		} else {
			p[rootB] = rootA;
			xr[rootB] = pa ^ pb ^ w;
			if (r[rootA] == r[rootB]) r[rootA]++;
		}
		return true;
	}
};
struct Form { int kind; int var; int sign; int cst; }; // kind 0 = const (cst 0=F,1=T,2=U), 1 = sign * x_var (sign 0 = +, 1 = negated)
int main() {
	if (!freopen("tribool.in", "r", stdin)) return 0;
	if (!freopen("tribool.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int c, t;
	if (!(cin >> c >> t)) return 0;
	while (t--) {
		int n, m;
		cin >> n >> m;
		vector<Form> cur(n + 1);
		for (int i = 1; i <= n; i++) cur[i] = {1, i, 0, 0};
		for (int s = 0; s < m; s++) {
			char v; cin >> v;
			if (v == 'T' || v == 'F' || v == 'U') {
				int i; cin >> i;
				cur[i] = {0, 0, 0, v == 'T' ? 1 : (v == 'F' ? 0 : 2)};
			} else {
				int i, j; cin >> i >> j;
				Form f = cur[j];
				if (v == '-') {
					if (f.kind == 0) { if (f.cst != 2) f.cst ^= 1; }
					else f.sign ^= 1;
				}
				cur[i] = f;
			}
		}
		DSU dsu(n);
		vector<int> pin(n + 1, -1); // per variable: -1 none, 0 F, 1 T, 2 U
		vector<char> bad(n + 1, 0);
		for (int i = 1; i <= n; i++) {
			if (cur[i].kind == 0) pin[i] = cur[i].cst;
			else {
				if (!dsu.unite(i, cur[i].var, cur[i].sign)) bad[i] = 1;
			}
		}
		struct Comp { int size = 0; bool hasTF = false, hasU = false, contra = false; };
		unordered_map<int, Comp> comps;
		vector<int> roots(n + 1);
		for (int i = 1; i <= n; i++) {
			auto f = dsu.find(i);
			roots[i] = f.first;
			comps[f.first].size++;
			if (bad[i]) comps[f.first].contra = true;
		}
		// pins: translate each pin into the root's frame; conflicting T/F pins -> contradiction
		unordered_map<int, int> rootPin; // root -> required value of the root variable (0/1), or 2 for U-forced
		for (int i = 1; i <= n; i++) if (pin[i] >= 0) {
			auto f = dsu.find(i);
			int root = f.first, par = f.second;
			if (pin[i] == 2) { comps[root].hasU = true; continue; }
			int need = pin[i] ^ par; // value the root variable must take
			auto it = rootPin.find(root);
			if (it == rootPin.end()) rootPin[root] = need;
			else if (it->second != need) comps[root].contra = true;
			comps[root].hasTF = true;
		}
		long long answer = 0;
		for (auto& [root, comp] : comps) {
			if (comp.contra || comp.hasU) answer += comp.size;
		}
		cout << answer << "\n";
	}
	return 0;
}
