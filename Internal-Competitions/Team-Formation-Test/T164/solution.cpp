// T164 Robos' Feast II
// Each batch runs the flood salt(C, T, P) on the tree with STATIC
// weights d_i: a node v receiving amount A from neighbour u keeps
// A * d_v / (tot[v] - d_u), where tot[v] = d_v + sum_{w~v} d_w, and
// passes A * d_w / (tot[v] - d_u) on to each other neighbour w.
// Every batch is salt(C, T, -1): the flood starts at C excluding no
// neighbour. The process is linear in the batch amounts. Let A(u->v)
// be the total amount arriving at v through edge u-v over all batches,
// and B_v = sum_u A(u->v)/(tot[v]-d_u) + sum_{batches at v} T/tot[v].
// Then city v's total salt is exactly d_v * B_v, and the flows satisfy
//   A(v->w) = d_w * (B_v - A(w->v)/(tot[v]-d_w)).
// Rooting the tree, A(child->parent) is an affine function of
// A(parent->child) (bottom-up pass), which makes A(parent->child) an
// affine function of B_parent; a top-down pass then fixes every B_v.
// All arithmetic in long double. O(N + Q).
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, Q;
	if (!(cin >> N >> Q)) return 0;
	vector<long double> d(N);
	for (int i = 0; i < N; i++) { long long x; cin >> x; d[i] = x; }
	struct Adj { int to; int id; };
	vector<vector<Adj>> adj(N);
	struct EdgeInfo { int a, b; };
	vector<EdgeInfo> edges;
	edges.reserve(max(0, N - 1));
	for (int i = 0; i < N - 1; i++) {
		int u, v; cin >> u >> v; --u; --v;
		int id = (int)edges.size();
		edges.push_back({u, v});
		adj[u].push_back({v, id});
		adj[v].push_back({u, id});
	}
	int E = edges.size();
	vector<long double> tot(N);
	for (int v = 0; v < N; v++) {
		long double s = d[v];
		for (auto e : adj[v]) s += d[e.to];
		tot[v] = s;
	}
	vector<long double> batchSum(N, 0);
	// batchAt per edge, per side: side 0 = at edges[id].a with P = edges[id].b
	vector<array<long double, 2>> batchAt(E);
	for (int i = 0; i < E; i++) batchAt[i] = {0, 0};
	// Batches are (C, T) pairs; every batch is salt(C, T, -1), so the
	// excluded neighbour never exists at a batch root and batchAt is
	// identically zero (the affine machinery below keeps the general
	// form, with all batchAt values 0).
	for (int i = 0; i < Q; i++) {
		int C; long double T;
		cin >> C >> T; --C;
		batchSum[C] += T / tot[C];
	}
	if (N == 1) {
		// no edges: every batch keeps everything (S = d_1, keeps T * d_1/d_1 = T)
		long double ans = 0;
		// batchSum[0] = sum T / d_0; answer = d_0 * batchSum[0]
		ans = d[0] * batchSum[0];
		cout.setf(ios::fixed); cout << setprecision(6) << (double)ans << "\n";
		return 0;
	}
	// root the tree at 0
	vector<int> parent(N, -1), parentEdge(N, -1), order;
	order.reserve(N);
	vector<int> st = {0};
	parent[0] = -2;
	while (!st.empty()) {
		int v = st.back(); st.pop_back();
		order.push_back(v);
		for (auto e : adj[v]) if (e.to != parent[v]) {
			if (parent[e.to] == -1) { parent[e.to] = v; parentEdge[e.to] = e.id; st.push_back(e.to); }
		}
	}
	parent[0] = -1;
	auto batchAtVal = [&](int v, int w, int eid) -> long double {
		// batchAt at node v with excluded neighbour w on edge eid
		return (edges[eid].a == v) ? batchAt[eid][0] : batchAt[eid][1];
	};
	vector<long double> upAlpha(E, 0), upBeta(E, 0);     // A(child->par) = upAlpha * A(par->child) + upBeta
	vector<long double> downGamma(E, 0), downDelta(E, 0); // A(par->child) = downGamma * B_par + downDelta
	vector<long double> nodeDen(N, 1), nodeConst(N, 0);
	// bottom-up
	for (int oi = N - 1; oi >= 0; oi--) {
		int v = order[oi];
		long double sumGamma = 0, sumDelta = 0;
		for (auto e : adj[v]) if (parent[e.to] == v) { // e.to is a child
			int c = e.to;
			long double alpha = upAlpha[e.id], beta = upBeta[e.id];
			long double denom = tot[v] - d[c];
			long double fac = 1.0L + d[c] * alpha / denom;
			long double gamma = d[c] / fac;
			long double delta = -(d[c] * (beta + batchAtVal(v, c, e.id)) / denom) / fac;
			downGamma[e.id] = gamma;
			downDelta[e.id] = delta;
			long double gp = alpha * gamma;          // gamma'_c
			long double dp = alpha * delta + beta;   // delta'_c
			sumGamma += gp / denom;
			sumDelta += dp / denom;
		}
		long double Den = 1.0L - sumGamma;
		long double Const = sumDelta + batchSum[v];
		nodeDen[v] = Den;
		nodeConst[v] = Const;
		if (parent[v] >= 0) {
			int p = parent[v];
			int eid = parentEdge[v];
			long double dp_ = d[p];
			long double denom = tot[v] - dp_;
			long double alpha = dp_ * (1.0L / Den - 1.0L) / denom;
			long double beta = dp_ * Const / Den - dp_ * batchAtVal(v, p, eid) / denom;
			upAlpha[eid] = alpha;
			upBeta[eid] = beta;
		}
	}
	// top-down
	vector<long double> Ain(N, 0), ans(N, 0);
	for (int oi = 0; oi < N; oi++) {
		int v = order[oi];
		long double dp_ = (parent[v] >= 0) ? d[parent[v]] : 0.0L;
		long double B = (Ain[v] / (tot[v] - dp_) + nodeConst[v]) / nodeDen[v];
		ans[v] = d[v] * B;
		for (auto e : adj[v]) if (parent[e.to] == v) {
			Ain[e.to] = downGamma[e.id] * B + downDelta[e.id];
		}
	}
	cout.setf(ios::fixed); cout << setprecision(6);
	for (int v = 0; v < N; v++) cout << ans[v] << "\n";
	return 0;
}
