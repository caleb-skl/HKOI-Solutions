// PL22H - HDL Shipping Service
// Shortest travel times from each gift location (normal
// weights) and from the headquarter (doubled weights) come
// from Dijkstra runs. For a candidate deadline T the
// instance is a bipartite transportation problem (gift
// stocks and HQ's unlimited stock on one side, demands on
// the other, an edge when the travel time is <= T), decided
// by max flow. The optimum is one of the finitely many
// source-to-sink travel times, so binary search over the
// sorted candidate values; if even the largest candidate
// fails, the answer is -1.
#include <bits/stdc++.h>
using namespace std;
const long long INF64 = (long long)4e18;

struct Dinic {
	struct E { int to, rev; long long cap; };
	int N;
	vector<vector<E>> G;
	vector<int> level, it;
	Dinic(int n) : N(n), G(n), level(n), it(n) {}
	void addEdge(int fr, int to, long long cap) {
		E a{to, (int)G[to].size(), cap};
		E b{fr, (int)G[fr].size(), 0};
		G[fr].push_back(a);
		G[to].push_back(b);
	}
	bool bfs(int s, int t) {
		fill(level.begin(), level.end(), -1);
		queue<int> q;
		level[s] = 0; q.push(s);
		while (!q.empty()) {
			int v = q.front(); q.pop();
			for (auto& e : G[v]) if (e.cap > 0 && level[e.to] < 0) {
				level[e.to] = level[v] + 1;
				q.push(e.to);
			}
		}
		return level[t] >= 0;
	}
	long long dfs(int v, int t, long long f) {
		if (v == t) return f;
		for (int& i = it[v]; i < (int)G[v].size(); i++) {
			E& e = G[v][i];
			if (e.cap > 0 && level[v] < level[e.to]) {
				long long d = dfs(e.to, t, min(f, e.cap));
				if (d > 0) {
					e.cap -= d;
					G[e.to][e.rev].cap += d;
					return d;
				}
			}
		}
		return 0;
	}
	long long maxflow(int s, int t) {
		long long flow = 0, f;
		while (bfs(s, t)) {
			fill(it.begin(), it.end(), 0);
			while ((f = dfs(s, t, INF64)) > 0) flow += f;
		}
		return flow;
	}
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M, P, Q;
	if (!(cin >> N >> M >> P >> Q)) return 0;
	vector<vector<pair<int, long long>>> adj(N + 1);
	struct EdgeInfo { int u, v; long long d; };
	vector<EdgeInfo> edges;
	edges.reserve(M);
	for (int i = 0; i < M; i++) {
		int u, v;
		long long d;
		cin >> u >> v >> d;
		edges.push_back({u, v, d});
		adj[u].push_back({v, d});
	}
	vector<int> X(P);
	vector<long long> A(P);
	for (int i = 0; i < P; i++) cin >> X[i] >> A[i];
	vector<int> Y(Q);
	vector<long long> B(Q);
	long long demand = 0;
	for (int j = 0; j < Q; j++) { cin >> Y[j] >> B[j]; demand += B[j]; }
	int Z;
	cin >> Z;
	auto dijkstra = [&](int src, long long mult) {
		vector<long long> dist(N + 1, INF64);
		dist[src] = 0;
		using pli = pair<long long, int>;
		priority_queue<pli, vector<pli>, greater<pli>> pq;
		pq.push({0, src});
		while (!pq.empty()) {
			auto [d, u] = pq.top(); pq.pop();
			if (d != dist[u]) continue;
			for (auto [v, w] : adj[u]) {
				long long nd = d + w * mult;
				if (nd < dist[v]) {
					dist[v] = nd;
					pq.push({nd, v});
				}
			}
		}
		return dist;
	};
	// travel[s][j]: time for source s (0..P-1 gifts, P = HQ) to reach sink j
	vector<vector<long long>> travel(P + 1, vector<long long>(Q, INF64));
	for (int i = 0; i < P; i++) {
		auto dist = dijkstra(X[i], 1);
		for (int j = 0; j < Q; j++) travel[i][j] = dist[Y[j]];
	}
	{
		auto dist = dijkstra(Z, 2);
		for (int j = 0; j < Q; j++) travel[P][j] = dist[Y[j]];
	}
	vector<long long> cand;
	for (int s = 0; s <= P; s++)
		for (int j = 0; j < Q; j++)
			if (travel[s][j] < INF64) cand.push_back(travel[s][j]);
	sort(cand.begin(), cand.end());
	cand.erase(unique(cand.begin(), cand.end()), cand.end());
	if (cand.empty()) { cout << -1 << '\n'; return 0; }
	auto feasible = [&](long long T) {
		int SRC = 0, SNK = 1 + (P + 1) + Q;
		Dinic dinic(SNK + 1);
		for (int i = 0; i < P; i++) dinic.addEdge(SRC, 1 + i, A[i]);
		dinic.addEdge(SRC, 1 + P, INF64); // headquarter: unlimited
		for (int j = 0; j < Q; j++) dinic.addEdge(1 + (P + 1) + j, SNK, B[j]);
		for (int s = 0; s <= P; s++)
			for (int j = 0; j < Q; j++)
				if (travel[s][j] <= T)
					dinic.addEdge(1 + s, 1 + (P + 1) + j, INF64);
		return dinic.maxflow(SRC, SNK) >= demand;
	};
	if (!feasible(cand.back())) { cout << -1 << '\n'; return 0; }
	int lo = 0, hi = (int)cand.size() - 1;
	while (lo < hi) {
		int mid = (lo + hi) / 2;
		if (feasible(cand[mid])) hi = mid;
		else lo = mid + 1;
	}
	cout << cand[lo] << '\n';
	return 0;
}
