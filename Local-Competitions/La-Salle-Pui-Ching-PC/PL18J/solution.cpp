// PL18J Jakanda Forever
// The two walkers meet at night iff dist(u, v) is even.
// dist parity = pd[u] XOR pd[v], where pd[x] is the
// parity of the root-to-x distance (the -2*dist(root,
// lca) term is even). Changing road i's length parity
// flips pd on the whole subtree below that road. Euler
// tour + Fenwick for subtree xor flips and point
// queries.
#include <bits/stdc++.h>
using namespace std;
struct BIT {
	int n;
	vector<int> bit;
	BIT(int n = 0): n(n), bit(n + 2, 0) {}
	void add(int idx, int val) { for (; idx <= n; idx += idx & -idx) bit[idx] ^= val; }
	void rangeFlip(int l, int r) { add(l, 1); if (r + 1 <= n) add(r + 1, 1); }
	int pointQuery(int idx) { int s = 0; for (; idx > 0; idx -= idx & -idx) s ^= bit[idx]; return s; }
};
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<vector<tuple<int, int, long long>>> adj(N + 1);
	vector<int> eu(N), ev(N);
	vector<long long> el(N);
	for (int i = 1; i <= N - 1; i++) {
		int u, v; long long l;
		cin >> u >> v >> l;
		eu[i] = u; ev[i] = v; el[i] = l;
		adj[u].push_back({v, i, l});
		adj[v].push_back({u, i, l});
	}
	vector<int> tin(N + 1), tout(N + 1), pd0(N + 1), edgeChild(N, 0), timer_(N + 1, 0);
	int timer = 0;
	// iterative DFS from root 1
	vector<int> itidx(N + 1, 0);
	vector<int> st;
	st.push_back(1);
	vector<int> par(N + 1, 0);
	par[1] = -1;
	vector<int> order;
	while (!st.empty()) {
		int v = st.back();
		if (itidx[v] == 0) { tin[v] = ++timer; }
		if (itidx[v] < (int)adj[v].size()) {
			auto [to, ei, l] = adj[v][itidx[v]++];
			if (to == par[v]) continue;
			par[to] = v;
			edgeChild[ei] = to;
			pd0[to] = pd0[v] ^ (int)(l & 1LL);
			st.push_back(to);
		} else {
			tout[v] = timer;
			st.pop_back();
		}
	}
	BIT bit(N + 2);
	int Q; cin >> Q;
	while (Q--) {
		int type; cin >> type;
		if (type == 1) {
			int u, v; cin >> u >> v;
			int pu = pd0[u] ^ bit.pointQuery(tin[u]);
			int pv = pd0[v] ^ bit.pointQuery(tin[v]);
			cout << ((pu ^ pv) == 0 ? "JAKANDA FOREVER" : "WE NEED BLACK PANDA") << "\n";
		} else {
			int i; long long l; cin >> i >> l;
			int oldPar = (int)(el[i] & 1LL), newPar = (int)(l & 1LL);
			if (oldPar != newPar) {
				int child = edgeChild[i];
				bit.rangeFlip(tin[child], tout[child]);
			}
			el[i] = l;
		}
	}
	return 0;
}
