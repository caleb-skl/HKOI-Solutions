// PL21A - Allowance Exhaustion
// Maximum weight of a closed walk of length exactly T
// at node 1 in an undirected graph with non-negative
// weights (N <= 1000, M <= 1e4, T <= 1e9).
// Method: DP for walk lengths up to B = 4N + 5. For
// larger T use max-plus eventual periodicity: with
// lambda = p/q the maximum cycle mean of the component
// of 1 (Karp's algorithm, exact fractions), the values
// g(T) satisfy g(T + d) = g(T) + lambda * d for all
// large T, where d is the cyclicity of the critical
// graph (tight arcs of the potentials for the scaled
// weights q*w - p, inside their SCCs). lambda * d is an
// integer because q divides every critical cycle
// length. Extrapolate from the largest computed length
// with the same residue mod d.
#include <bits/stdc++.h>
using namespace std;
const long long NEG = (long long)-4e18;

long long llgcd(long long a, long long b) {
	if (a < 0) a = -a;
	if (b < 0) b = -b;
	while (b) { long long t = a % b; a = b; b = t; }
	return a;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	long long T;
	if (!(cin >> N >> M >> T)) return 0;
	struct Edge { int u, v; long long w; };
	vector<Edge> edges;
	vector<vector<pair<int, long long>>> adj(N + 1);
	vector<vector<int>> adjU(N + 1);
	for (int i = 0; i < M; i++) {
		int u, v; long long w;
		cin >> u >> v >> w;
		edges.push_back({u, v, w});
		adj[u].push_back({v, w});
		adj[v].push_back({u, w});
		adjU[u].push_back(v);
		adjU[v].push_back(u);
	}
	// component of node 1
	vector<char> inComp(N + 1, 0);
	{
		vector<int> st = {1};
		inComp[1] = 1;
		while (!st.empty()) {
			int u = st.back(); st.pop_back();
			for (int v : adjU[u]) if (!inComp[v]) { inComp[v] = 1; st.push_back(v); }
		}
	}
	long long B = 4LL * N + 5;
	long long Blim = min(T, B);
	// DP over walk lengths; gall[t] = best closed walk of length t at 1
	vector<long long> gall(Blim + 1, NEG);
	vector<long long> cur(N + 1, NEG), nxt(N + 1, NEG);
	cur[1] = 0;
	gall[0] = 0;
	for (long long t = 1; t <= Blim; t++) {
		fill(nxt.begin(), nxt.end(), NEG);
		for (auto& e : edges) {
			if (cur[e.u] != NEG) nxt[e.v] = max(nxt[e.v], cur[e.u] + e.w);
			if (cur[e.v] != NEG) nxt[e.u] = max(nxt[e.u], cur[e.v] + e.w);
		}
		cur.swap(nxt);
		gall[t] = cur[1];
	}
	if (T <= B) {
		cout << (gall[T] == NEG ? -1 : gall[T]) << "\n";
		return 0;
	}
	// T > B: need eventual periodicity.
	if (adjU[1].empty()) { cout << -1 << "\n"; return 0; }
	// nodes of the component, reindexed 0..n'-1
	vector<int> id(N + 1, -1), nodes;
	for (int v = 1; v <= N; v++) if (inComp[v]) { id[v] = (int)nodes.size(); nodes.push_back(v); }
	int n2 = (int)nodes.size();
	struct Arc { int u, v; long long w; };
	vector<Arc> arcs;
	for (auto& e : edges) if (inComp[e.u]) {
		arcs.push_back({id[e.u], id[e.v], e.w});
		arcs.push_back({id[e.v], id[e.u], e.w});
	}
	// Karp: F[k][v], F[0][v] = 0 (super-source)
	vector<vector<long long>> F(n2 + 1, vector<long long>(n2, NEG));
	for (int v = 0; v < n2; v++) F[0][v] = 0;
	for (int k = 0; k < n2; k++) {
		for (auto& a : arcs) if (F[k][a.u] != NEG)
			F[k + 1][a.v] = max(F[k + 1][a.v], F[k][a.u] + a.w);
	}
	// lambda = max_v min_{k<n2} (F[n2][v] - F[k][v]) / (n2 - k), exact
	long long p = 0, q = 1; // lambda = p/q
	bool first = true;
	for (int v = 0; v < n2; v++) {
		long long bp = 0, bq = 1;
		bool bf = true;
		for (int k = 0; k < n2; k++) {
			if (F[k][v] == NEG) continue;
			long long num = F[n2][v] - F[k][v];
			long long den = n2 - k;
			if (bf || (__int128)num * bq < (__int128)bp * den) { bp = num; bq = den; bf = false; }
		}
		if (bf) continue;
		if (first || (__int128)bp * q > (__int128)p * bq) { p = bp; q = bq; first = false; }
	}
	{
		long long g = llgcd(p, q);
		if (g > 0) { p /= g; q /= g; }
	}
	// potentials for w'(e) = q*w - p via Bellman-Ford (max cycle mean 0)
	vector<long long> pot(n2, 0);
	for (int i = 0; i < n2; i++) {
		bool changed = false;
		for (auto& a : arcs) {
			__int128 cand = (__int128)pot[a.u] + (__int128)q * a.w - p;
			if (cand > pot[a.v]) { pot[a.v] = (long long)cand; changed = true; }
		}
		if (!changed) break;
	}
	// tight arcs
	vector<vector<int>> tadj(n2), tadjR(n2);
	vector<Arc> tarcs;
	for (auto& a : arcs) {
		__int128 lhs = (__int128)pot[a.u] + (__int128)q * a.w - p;
		if (lhs == pot[a.v]) {
			tarcs.push_back(a);
			tadj[a.u].push_back(a.v);
			tadjR[a.v].push_back(a.u);
		}
	}
	// SCCs of the tight graph (iterative Kosaraju)
	vector<int> comp2(n2, -1);
	{
		vector<char> vis(n2, 0);
		vector<int> order2;
		for (int s = 0; s < n2; s++) if (!vis[s]) {
			vector<pair<int, int>> st;
			st.push_back({s, 0});
			vis[s] = 1;
			while (!st.empty()) {
				int u = st.back().first;
				int& i = st.back().second;
				if (i < (int)tadj[u].size()) {
					int v = tadj[u][i++];
					if (!vis[v]) { vis[v] = 1; st.push_back({v, 0}); }
				} else { order2.push_back(u); st.pop_back(); }
			}
		}
		int cn = 0;
		for (int oi = (int)order2.size() - 1; oi >= 0; oi--) {
			int s = order2[oi];
			if (comp2[s] >= 0) continue;
			vector<int> st = {s};
			comp2[s] = cn;
			while (!st.empty()) {
				int u = st.back(); st.pop_back();
				for (int v : tadjR[u]) if (comp2[v] < 0) { comp2[v] = cn; st.push_back(v); }
			}
			cn++;
		}
	}
	vector<int> compSize2(n2, 0);
	for (int c : comp2) compSize2[c]++;
	// period per critical SCC, then gcd
	long long dstar = 0;
	vector<int> level(n2, INT_MIN);
	for (int c = 0; c < n2; c++) {
		if (compSize2[c] < 2) continue;
		int root = -1;
		for (int v = 0; v < n2; v++) if (comp2[v] == c) { root = v; break; }
		long long dcyc = 0;
		vector<int> st = {root};
		level[root] = 0;
		vector<int> members = {root};
		while (!st.empty()) {
			int u = st.back(); st.pop_back();
			for (int v : tadj[u]) if (comp2[v] == c && level[v] == INT_MIN) {
				level[v] = level[u] + 1;
				st.push_back(v);
				members.push_back(v);
			}
		}
		for (auto& a : tarcs) if (comp2[a.u] == c && comp2[a.v] == c) {
			long long g = llgcd(dcyc, (long long)level[a.u] + 1 - level[a.v]);
			dcyc = g;
		}
		for (int v : members) level[v] = INT_MIN;
		if (dcyc > 0) dstar = llgcd(dstar, dcyc);
	}
	if (dstar == 0) dstar = 2; // fallback; should not happen when an edge exists
	// extrapolate: largest T0 <= B with T0 == T (mod dstar)
	long long rem = ((T % dstar) + dstar) % dstar;
	long long T0 = -1;
	for (long long t = Blim; t >= 0; t--) {
		if (((t % dstar) + dstar) % dstar == rem) { T0 = t; break; }
	}
	if (T0 < 0 || gall[T0] == NEG) { cout << -1 << "\n"; return 0; }
	long long inc = p * (dstar / q); // lambda * dstar, an integer
	__int128 ans = (__int128)gall[T0] + (__int128)((T - T0) / dstar) * inc;
	long long out = (long long)ans;
	cout << out << "\n";
	return 0;
}
