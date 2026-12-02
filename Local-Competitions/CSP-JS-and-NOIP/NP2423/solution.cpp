// NP2423 樹的遍歷 (traverse)
// A DFS tree of the line graph L(T) is exactly a choice,
// for every vertex v, of a Hamiltonian path P_v on the
// edges incident to v; the union over v is always a
// spanning tree of L(T). A start edge s generates the
// tree iff for every v the edge g_v(s) (the edge at v on
// the T-path from s to v) is an end of P_v. Inclusion-
// exclusion over key starts: N(S) = prod_v (deg(v) -
// |G_v(S)|)! where G_v(S) is the set of directions from
// v toward S; N(S) = 0 unless the edges of S lie on a
// common path. The subset sum telescopes: only singletons
// and "consecutive" key pairs (no key edge on the path
// between them) survive, giving
//   answer = F * (|K| - sum over consecutive pairs of
//            prod_{v on the connecting segment} 1/(deg(v)-1))
// with F = prod_v (deg(v)-1)!. Consecutive pairs are the
// boundary pairs of the components of U minus key edges
// (U = minimal subtree spanning the key edges); each
// component contributes a path-product pair sum computed
// by a tree DP.
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;
long long modpow(long long b, long long e) {
	long long r = 1;
	while (e) {
		if (e & 1) r = r * b % MOD;
		b = b * b % MOD;
		e >>= 1;
	}
	return r;
}
int main() {
	if (!freopen("traverse.in", "r", stdin)) return 0;
	if (!freopen("traverse.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int c, T;
	if (!(cin >> c >> T)) return 0;
	// factorials up to 100000 (max degree)
	const int MAXN = 100000;
	vector<long long> fact(MAXN + 1);
	fact[0] = 1;
	for (int i = 1; i <= MAXN; i++) fact[i] = fact[i - 1] * i % MOD;
	const long long INV2 = (MOD + 1) / 2;
	while (T--) {
		int n, k;
		cin >> n >> k;
		vector<int> U(n - 1), V(n - 1);
		vector<vector<pair<int, int>>> adj(n + 1);
		vector<int> deg(n + 1, 0);
		for (int i = 0; i < n - 1; i++) {
			cin >> U[i] >> V[i];
			adj[U[i]].push_back({V[i], i});
			adj[V[i]].push_back({U[i], i});
			deg[U[i]]++; deg[V[i]]++;
		}
		vector<char> isKey(n - 1, 0);
		for (int i = 0; i < k; i++) {
			int e; cin >> e; --e;
			isKey[e] = 1;
		}
		long long F = 1;
		for (int v = 1; v <= n; v++) if (deg[v] >= 1) F = F * fact[deg[v] - 1] % MOD;
		if (k == 1) {
			cout << F << "\n";
			continue;
		}
		// root the tree at 1 (iterative)
		vector<int> parent(n + 1, 0), parEdge(n + 1, -1), order;
		order.reserve(n);
		order.push_back(1);
		parent[1] = -1;
		for (size_t idx = 0; idx < order.size(); idx++) {
			int u = order[idx];
			for (auto [w, ei] : adj[u]) if (w != parent[u]) {
				parent[w] = u; parEdge[w] = ei; order.push_back(w);
			}
		}
		// sub[v] = # key edges in subtree of v (incl. edge to parent if key)
		vector<int> sub(n + 1, 0);
		for (int idx = n - 1; idx >= 0; idx--) {
			int v = order[idx];
			int cnt = (v != 1 && isKey[parEdge[v]]) ? 1 : 0;
			for (auto [w, ei] : adj[v]) if (parent[w] == v) cnt += sub[w];
			sub[v] = cnt;
		}
		vector<char> inU(n - 1, 0);
		for (int i = 0; i < n - 1; i++) {
			if (isKey[i]) { inU[i] = 1; continue; }
			int child = (parent[U[i]] == V[i]) ? U[i] : V[i];
			int below = sub[child];
			inU[i] = (below >= 1 && k - below >= 1);
		}
		// components of U minus key edges, over vertices
		vector<int> comp(n + 1, -1);
		vector<vector<int>> comps;
		for (int v = 1; v <= n; v++) if (comp[v] == -1) {
			int id = (int)comps.size();
			vector<int> members;
			vector<int> stack = {v};
			comp[v] = id;
			while (!stack.empty()) {
				int x = stack.back(); stack.pop_back();
				members.push_back(x);
				for (auto [w, ei] : adj[x]) {
					if (inU[ei] && !isKey[ei] && comp[w] == -1) {
						comp[w] = id; stack.push_back(w);
					}
				}
			}
			comps.push_back(move(members));
		}
		long long pairSum = 0;
		vector<int> cntKey(n + 1, 0);
		for (int i = 0; i < n - 1; i++) if (isKey[i]) { cntKey[U[i]]++; cntKey[V[i]]++; }
		vector<long long> wgt(n + 1, 0);
		for (int v = 1; v <= n; v++) if (deg[v] >= 2) wgt[v] = modpow(deg[v] - 1, MOD - 2);
		// per component tree DP
		vector<int> par2(n + 1);
		vector<long long> Eval(n + 1), Tot(n + 1);
		for (auto& members : comps) {
			long long totBoundary = 0;
			for (int v : members) totBoundary += cntKey[v];
			if (totBoundary < 2) continue;
			int root = members[0];
			// iterative DFS for parents within the component
			vector<int> ord;
			ord.push_back(root);
			ord.push_back(root);
			par2[root] = -1;
			for (size_t i = 0; i < ord.size(); i++) {
				int x = ord[i];
				for (auto [w, ei] : adj[x]) {
					if (inU[ei] && !isKey[ei] && comp[w] == comp[x] && w != par2[x] && par2[w] == 0) {
						par2[w] = x; ord.push_back(w);
					}
				}
			}
			for (int idx = (int)ord.size() - 1; idx >= 0; idx--) {
				int v = ord[idx];
				long long sumS = 0, sumS2 = 0, sumTot = 0;
				for (auto [w, ei] : adj[v]) {
					if (par2[w] == v) {
						long long S = wgt[w] * ((Eval[w] + cntKey[w]) % MOD) % MOD;
						sumS = (sumS + S) % MOD;
						sumS2 = (sumS2 + S * S) % MOD;
						sumTot = (sumTot + Tot[w]) % MOD;
					}
				}
				long long cross = (sumS * sumS % MOD - sumS2 + MOD) % MOD * INV2 % MOD;
				long long t = (sumTot + wgt[v] * ((cross + cntKey[v] * sumS) % MOD)) % MOD;
				t = (t + (long long)cntKey[v] * (cntKey[v] - 1) / 2 % MOD * wgt[v]) % MOD;
				Tot[v] = t;
				Eval[v] = sumS;
			}
			pairSum = (pairSum + Tot[root]) % MOD;
			for (int v : members) par2[v] = 0;
		}
		long long ans = F * ((k - pairSum) % MOD + MOD) % MOD;
		cout << ans << "\n";
	}
	return 0;
}