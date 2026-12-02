// T172 City Reform
// For query (x, y) the cycle is the tree path x-y; the answer is the maximum
// distance from any node to that path. For a node u on the path, only the
// branches hanging off the path matter: precompute at every node the three
// largest branch depths (max distance into each incident direction). A path
// node excludes at most two directions (its path neighbours), so its hanging
// height is one of its top three branch values. Interior chain nodes are
// answered in bulk with heavy-light decomposition + a sparse table over
// base[u] = height of u excluding {parent, heavy child}; segment bottoms,
// endpoints and the LCA are handled directly from the top-3 lists.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, Q;
	if (!(cin >> N >> Q)) return 0;
	vector<vector<pair<int,int>>> adj(N + 1);
	vector<array<int,3>> edges(N - 1);
	for (int i = 0; i < N - 1; i++) {
		int u, v, w; cin >> u >> v >> w;
		edges[i] = {u, v, w};
		adj[u].push_back({v, w});
		adj[v].push_back({u, w});
	}
	const int LOG = 20;
	vector<array<int,20>> up(N + 1);
	vector<int> depth(N + 1, 0), parent(N + 1, 0), pw(N + 1, 0), heavy(N + 1, -1), subSize(N + 1, 0);
	vector<int> order;
	order.reserve(N);
	// iterative DFS from root 1
	{
		vector<int> st; st.push_back(1);
		parent[1] = -1;
		while (!st.empty()) {
			int u = st.back(); st.pop_back();
			order.push_back(u);
			for (auto [to, w] : adj[u]) if (to != parent[u]) {
				parent[to] = u; pw[to] = w; depth[to] = depth[u] + 1;
				st.push_back(to);
			}
		}
	}
	for (int u = 1; u <= N; u++) up[u][0] = parent[u] > 0 ? parent[u] : u;
	for (int k = 1; k < LOG; k++) for (int u = 1; u <= N; u++) up[u][k] = up[ up[u][k-1] ][k-1];
	// down1: max distance from u into its subtree
	vector<long long> down1(N + 1, 0);
	for (int i = N - 1; i >= 0; i--) {
		int u = order[i];
		subSize[u] = 1;
		long long best = 0; int bestChild = -1, bestSub = 0;
		for (auto [to, w] : adj[u]) if (to != parent[u]) {
			subSize[u] += subSize[to];
			if (subSize[to] > bestSub) { bestSub = subSize[to]; bestChild = to; }
			best = max(best, (long long)w + down1[to]);
		}
		down1[u] = best;
		heavy[u] = bestChild;
	}
	// top-3 branch list per node: (value, neighbour id), sorted desc; dummy (0,-2)
	struct Br { long long val; int nb; };
	vector<array<Br,3>> top3(N + 1);
	auto addBranch = [&](array<Br,3> &t, long long val, int nb) {
		Br b{val, nb};
		for (int i = 0; i < 3; i++) if (b.val > t[i].val) swap(b, t[i]);
	};
	for (int u = 1; u <= N; u++) top3[u] = {Br{0,-2}, Br{0,-2}, Br{0,-2}};
	// upDist[u]: max distance from u going outside its subtree (valid if parent exists)
	vector<long long> upDist(N + 1, LLONG_MIN/4);
	for (int i = 0; i < N; i++) {
		int u = order[i];
		// build top3 for u: children branches + parent branch
		for (auto [to, w] : adj[u]) if (to != parent[u]) addBranch(top3[u], (long long)w + down1[to], to);
		if (parent[u] > 0) addBranch(top3[u], upDist[u], parent[u]);
		// propagate upDist to children
		for (auto [to, w] : adj[u]) if (to != parent[u]) {
			long long best = 0;
			for (int k = 0; k < 3; k++) if (top3[u][k].nb != to) { best = top3[u][k].val; break; }
			upDist[to] = (long long)w + best;
		}
	}
	auto bestExcl = [&](int u, int e1, int e2) -> long long {
		for (int k = 0; k < 3; k++) {
			int nb = top3[u][k].nb;
			if (nb != e1 && nb != e2) return top3[u][k].val;
		}
		return 0;
	};
	// HLD
	vector<int> head(N + 1), pos(N + 1);
	int curPos = 0;
	{
		// iterative decomposition: process heavy paths
		vector<pair<int,int>> st; // (node, head of its path)
		st.push_back({1, 1});
		while (!st.empty()) {
			auto [u0, h0] = st.back(); st.pop_back();
			int u = u0, h = h0;
			while (u != -1) {
				head[u] = h; pos[u] = curPos++;
				// push light children
				for (auto [to, w] : adj[u]) if (to != parent[u] && to != heavy[u]) st.push_back({to, to});
				u = heavy[u];
			}
		}
	}
	vector<long long> base(N + 1);
	for (int u = 1; u <= N; u++) base[pos[u]] = bestExcl(u, parent[u] > 0 ? parent[u] : -1, heavy[u]);
	// sparse table for RMQ max over base
	int LG = 1; while ((1 << LG) <= N) LG++;
	vector<vector<long long>> st(LG, vector<long long>(N));
	st[0] = base;
	for (int k = 1; k < LG; k++) for (int i = 0; i + (1 << k) <= N; i++) st[k][i] = max(st[k-1][i], st[k-1][i + (1 << (k-1))]);
	vector<int> lgv(N + 1); lgv[1] = 0; for (int i = 2; i <= N; i++) lgv[i] = lgv[i/2] + 1;
	auto rangeMax = [&](int l, int r) -> long long { // inclusive; requires l <= r
		int k = lgv[r - l + 1];
		return max(st[k][l], st[k][r - (1 << k) + 1]);
	};
	auto lca = [&](int a, int b) {
		if (depth[a] < depth[b]) swap(a, b);
		int diff = depth[a] - depth[b];
		for (int k = 0; k < LOG; k++) if (diff >> k & 1) a = up[a][k];
		if (a == b) return a;
		for (int k = LOG - 1; k >= 0; k--) if (up[a][k] != up[b][k]) { a = up[a][k]; b = up[b][k]; }
		return parent[a];
	};
	auto childTowards = [&](int anc, int desc) { // node just below anc on path to desc; anc != desc, anc is ancestor of desc
		int diff = depth[desc] - depth[anc] - 1;
		int node = desc;
		for (int k = 0; k < LOG; k++) if (diff >> k & 1) node = up[node][k];
		return node;
	};
	// max over interior nodes of chain z -> anc (both endpoints excluded); z is in anc's subtree, z != anc
	auto chainInterior = [&](int z0, int anc, int endpoint) -> long long {
		long long ans = 0;
		int z = z0;
		int childBelow = -1; // light child of current bottom node z (towards z0), if z != z0
		while (head[z] != head[anc]) {
			int h = head[z];
			// nodes [h, z): base range over positions pos[h] .. pos[z]-1
			if (pos[h] <= pos[z] - 1) ans = max(ans, rangeMax(pos[h], pos[z] - 1));
			// bottom node z itself: if it is not the endpoint, its chain-child is childBelow
			if (z != endpoint) ans = max(ans, bestExcl(z, parent[z], childBelow));
			childBelow = h;
			z = parent[h];
		}
		// final piece: nodes (anc, z]
		if (pos[anc] + 1 <= pos[z] - 1) ans = max(ans, rangeMax(pos[anc] + 1, pos[z] - 1));
		if (z != anc && z != endpoint) ans = max(ans, bestExcl(z, parent[z], childBelow));
		return ans;
	};
	for (int i = 0; i < Q; i++) {
		int x, y; cin >> x >> y;
		int L = lca(x, y);
		long long ans = 0;
		// endpoints x and y
		int nextX = (x == L) ? childTowards(L, y) : parent[x];
		ans = max(ans, bestExcl(x, nextX, -1));
		int nextY = (y == L) ? childTowards(L, x) : parent[y];
		ans = max(ans, bestExcl(y, nextY, -1));
		// LCA itself if it is a strict interior node
		if (L != x && L != y) ans = max(ans, bestExcl(L, childTowards(L, x), childTowards(L, y)));
		// chains
		if (x != L) ans = max(ans, chainInterior(x, L, x));
		if (y != L) ans = max(ans, chainInterior(y, L, y));
		cout << ans << '\n';
	}
	return 0;
}
