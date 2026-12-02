// NP2304 旅遊巴士 (bus)
// Xiao Z enters at a multiple of k, walks without ever
// waiting, and must leave at a multiple of k. For a
// fixed walk, shifting the start by multiples of k
// keeps every edge constraint satisfiable, so from a
// state (v, r = time mod k) reached at earliest time t,
// an edge with opening time a can be taken at the
// earliest departure t' >= max(t, a) with t' = t (mod k),
// arriving at t' + 1. Dijkstra over (v, r); the answer
// is dist[n][0], or -1 if unreachable.
#include <bits/stdc++.h>
using namespace std;
int main() {
	if (!freopen("bus.in", "r", stdin)) return 0;
	if (!freopen("bus.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m;
	long long k;
	if (!(cin >> n >> m >> k)) return 0;
	vector<vector<pair<int, long long>>> adj(n + 1);
	for (int i = 0; i < m; i++) {
		int u, v;
		long long a;
		cin >> u >> v >> a;
		adj[u].push_back({v, a});
	}
	const long long INF = (long long)4e18;
	int K = (int)k;
	vector<vector<long long>> dist(n + 1, vector<long long>(K, INF));
	using Node = tuple<long long, int, int>; // time, vertex, residue
	priority_queue<Node, vector<Node>, greater<Node>> pq;
	dist[1][0] = 0;
	pq.push({0, 1, 0});
	while (!pq.empty()) {
		auto [t, u, r] = pq.top(); pq.pop();
		if (t != dist[u][r]) continue;
		if (u == n && r == 0) break;
		for (auto [v, a] : adj[u]) {
			long long tp = t;
			if (tp < a) tp = t + (a - t + k - 1) / k * k;
			long long nt = tp + 1;
			int nr = (int)(nt % k);
			if (nt < dist[v][nr]) {
				dist[v][nr] = nt;
				pq.push({nt, v, nr});
			}
		}
	}
	if (dist[n][0] == INF) cout << -1 << "\n";
	else cout << dist[n][0] << "\n";
	return 0;
}
