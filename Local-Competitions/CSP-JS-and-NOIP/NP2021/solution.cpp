// NP2021 - Drainage System
// Flow is pushed through the DAG in topological order as
// exact fractions. Every inlet-to-outlet path has at most
// 10 intermediate nodes, so each path's denominator is a
// product of at most 11 out-degrees (each <= 5): all
// denominators are 5-smooth and divide 2^22 * 3^11 * 5^11,
// and every node's total is at most m <= 10, so __int128
// arithmetic stays in range throughout.
#include <bits/stdc++.h>
using namespace std;
using i128 = __int128_t;

static i128 igcd(i128 a, i128 b) {
	if (a < 0) a = -a;
	if (b < 0) b = -b;
	while (b != 0) {
		i128 t = a % b;
		a = b;
		b = t;
	}
	return a;
}

struct Frac {
	i128 p = 0; // numerator
	i128 q = 1; // denominator > 0, gcd(|p|, q) = 1
	void add(const Frac& o) {
		if (o.p == 0) return;
		if (p == 0) { *this = o; return; }
		i128 g = igcd(q, o.q);
		i128 np = p * (o.q / g) + o.p * (q / g);
		i128 nq = q / g * o.q;
		if (np == 0) { p = 0; q = 1; return; }
		i128 g2 = igcd(np, nq);
		p = np / g2;
		q = nq / g2;
	}
	// value divided by d (d >= 1), reduced
	Frac dividedBy(int d) const {
		if (p == 0) return *this;
		i128 g = igcd(p, (i128)d);
		Frac r;
		r.p = p / g;
		r.q = q * (d / (long long)g);
		// q may share factors with d/g only through p's gcd already taken;
		// reduce once more for safety
		i128 g2 = igcd(r.p, r.q);
		r.p /= g2;
		r.q /= g2;
		return r;
	}
};

static string toString(i128 v) {
	if (v == 0) return "0";
	bool neg = v < 0;
	if (neg) v = -v;
	string s;
	while (v > 0) {
		s.push_back('0' + (int)(v % 10));
		v /= 10;
	}
	if (neg) s.push_back('-');
	reverse(s.begin(), s.end());
	return s;
}

int main() {
	if (!freopen("water.in", "r", stdin)) return 0;
	if (!freopen("water.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m;
	if (!(cin >> n >> m)) return 0;
	vector<vector<int>> adj(n + 1);
	vector<int> indeg(n + 1, 0);
	for (int i = 1; i <= n; i++) {
		int d;
		cin >> d;
		adj[i].reserve(d);
		for (int j = 0; j < d; j++) {
			int a;
			cin >> a;
			adj[i].push_back(a);
			indeg[a]++;
		}
	}
	// topological order (Kahn)
	vector<int> topo;
	topo.reserve(n);
	queue<int> qq;
	for (int i = 1; i <= n; i++) if (indeg[i] == 0) qq.push(i);
	while (!qq.empty()) {
		int u = qq.front(); qq.pop();
		topo.push_back(u);
		for (int v : adj[u]) if (--indeg[v] == 0) qq.push(v);
	}
	vector<Frac> flow(n + 1);
	for (int i = 1; i <= m; i++) flow[i].p = 1; // each inlet receives 1
	for (int u : topo) {
		if (flow[u].p == 0 || adj[u].empty()) continue;
		Frac share = flow[u].dividedBy((int)adj[u].size());
		for (int v : adj[u]) flow[v].add(share);
	}
	for (int i = 1; i <= n; i++) {
		if (adj[i].empty()) {
			cout << toString(flow[i].p) << ' ' << toString(flow[i].q) << '\n';
		}
	}
	return 0;
}
