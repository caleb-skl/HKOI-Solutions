// NP2223 - Building Barracks (barrack)
// Count pairs (S, G): S a non-empty set of cities
// (barracks), G a set of guarded roads, such that
// deleting any single unguarded road leaves S mutually
// reachable. Only bridges matter: deleting a non-bridge
// never disconnects anything. Contract the
// 2-edge-connected components; the bridges form a tree.
// For a support U (components meeting S) every bridge of
// the minimal subtree spanning U must be guarded, all
// other roads are free, giving a factor 2^(m - |tau(U)|).
// With w_i = 2^|C_i| - 1 and z = 1/2 the answer is
// 2^m * F, F = sum over non-empty U of prod w_i *
// z^|tau(U)|, evaluated by a tree DP with three states
// per node (sums over configurations of the subtree,
// weighted by prod w * z^(spanning edges inside)):
//   A_u: spanning tree of U contains u;
//   B_u: spanning tree of U avoids u;
//   C_u: weight of U measured with tau(U + {u}).
// For a child v, a non-empty part either stays detached
// (only possible if nothing outside its subtree is
// chosen) or joins through v with factor z * (C_v - 1).
// With P = prod_v (1 + z (C_v - 1)):
//   C_u = (1 + w_u) * P
//   A_u = w_u * P + (P - 1 - sum_v z (C_v - 1))
//   B_u = 1 + sum_v (A_v + B_v - 1)
// and F = A_root + B_root - 1.
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;
const long long INV2 = 500000004;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!freopen("barrack.in", "r", stdin)) return 0;
	freopen("barrack.out", "w", stdout);
	int n, m;
	if (!(cin >> n >> m)) return 0;
	vector<int> U(m), V(m);
	vector<vector<pair<int, int>>> adj(n);
	for (int i = 0; i < m; i++) {
		int u, v;
		cin >> u >> v;
		--u; --v;
		U[i] = u; V[i] = v;
		adj[u].push_back({v, i});
		adj[v].push_back({u, i});
	}
	// iterative DFS for bridges
	vector<int> disc(n, 0), low(n, 0);
	vector<char> isBridge(m, 0);
	int timer = 0;
	struct Frame { int u, parentEdge; size_t idx; };
	for (int start = 0; start < n; start++) {
		if (disc[start]) continue;
		vector<Frame> st;
		st.push_back({start, -1, 0});
		disc[start] = low[start] = ++timer;
		vector<int> parentNode;
		parentNode.push_back(-1);
		while (!st.empty()) {
			Frame& fr = st.back();
			int u = fr.u;
			if (fr.idx < adj[u].size()) {
				auto [v, eid] = adj[u][fr.idx++];
				if (eid == fr.parentEdge) continue;
				if (disc[v]) {
					low[u] = min(low[u], disc[v]);
				} else {
					disc[v] = low[v] = ++timer;
					st.push_back({v, eid, 0});
					parentNode.push_back(u);
				}
			} else {
				int p = parentNode.back();
				parentNode.pop_back();
				st.pop_back();
				if (p >= 0) {
					low[p] = min(low[p], low[u]);
					if (low[u] > disc[p]) isBridge[fr.parentEdge] = 1;
				}
			}
		}
	}
	// components ignoring bridges
	vector<int> comp(n, -1);
	int cnum = 0;
	vector<int> stack2;
	for (int s = 0; s < n; s++) {
		if (comp[s] >= 0) continue;
		comp[s] = cnum;
		stack2.push_back(s);
		while (!stack2.empty()) {
			int u = stack2.back(); stack2.pop_back();
			for (auto [v, eid] : adj[u]) {
				if (isBridge[eid]) continue;
				if (comp[v] < 0) { comp[v] = cnum; stack2.push_back(v); }
			}
		}
		cnum++;
	}
	vector<long long> compSize(cnum, 0);
	for (int i = 0; i < n; i++) compSize[comp[i]]++;
	// bridge tree
	vector<vector<int>> tree(cnum);
	for (int i = 0; i < m; i++) if (isBridge[i]) {
		int a = comp[U[i]], b = comp[V[i]];
		tree[a].push_back(b);
		tree[b].push_back(a);
	}
	// powers of 2
	vector<long long> pow2(max(n, m) + 1);
	pow2[0] = 1;
	for (size_t i = 1; i < pow2.size(); i++) pow2[i] = pow2[i - 1] * 2 % MOD;
	vector<long long> w(cnum);
	for (int i = 0; i < cnum; i++) w[i] = (pow2[compSize[i]] + MOD - 1) % MOD;
	// tree DP, iterative postorder from root 0
	vector<int> parent(cnum, -1);
	vector<int> order;
	order.reserve(cnum);
	order.push_back(0);
	parent[0] = -2;
	for (size_t i = 0; i < order.size(); i++) {
		int u = order[i];
		for (int v : tree[u]) if (parent[v] == -1) {
			parent[v] = u;
			order.push_back(v);
		}
	}
	vector<long long> A(cnum, 0), B(cnum, 0), C(cnum, 0);
	for (int oi = cnum - 1; oi >= 0; oi--) {
		int u = order[oi];
		long long P = 1, Sz = 0, Sdet = 0;
		for (int v : tree[u]) if (parent[v] == u) {
			long long join = (1 + INV2 * ((C[v] - 1 + MOD) % MOD)) % MOD;
			P = P * join % MOD;
			Sz = (Sz + INV2 * ((C[v] - 1 + MOD) % MOD)) % MOD;
			Sdet = (Sdet + A[v] + B[v] - 1) % MOD;
		}
		C[u] = (1 + w[u]) % MOD * P % MOD;
		A[u] = (w[u] * P + (P - 1 - Sz)) % MOD;
		B[u] = (1 + Sdet) % MOD;
	}
	long long F = (A[0] + B[0] - 1) % MOD;
	long long ans = pow2[m] * ((F + MOD) % MOD) % MOD;
	cout << ans << "\n";
	return 0;
}
