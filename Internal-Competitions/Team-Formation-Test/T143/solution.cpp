// T143 Territory
// Each village belongs to the kingdom whose capital is the unique
// closest (shortest-path distance); ties and unreachable villages
// are neutral (0). Multi-source Dijkstra where each node tracks
// (distance, source kingdom, contested). Relaxing with an equal
// distance from a different source, or from a contested node, marks
// the target contested; the flag propagates onward because a node
// reached at its best distance through a contested node also has
// two distinct closest capitals.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m, k;
	if (!(cin >> n >> m >> k)) return 0;
	vector<int> cap(k);
	for (int i = 0; i < k; i++) { cin >> cap[i]; --cap[i]; }
	vector<vector<pair<int, int>>> adj(n);
	for (int i = 0; i < m; i++) {
		int x, y, l;
		cin >> x >> y >> l; --x; --y;
		adj[x].push_back({y, l});
		adj[y].push_back({x, l});
	}
	const long long INF = (long long)4e18;
	vector<long long> dist(n, INF);
	vector<int> src(n, 0);
	vector<char> contested(n, 0);
	using Node = tuple<long long, int>; // (dist, vertex)
	priority_queue<Node, vector<Node>, greater<Node>> pq;
	for (int j = 0; j < k; j++) {
		int v = cap[j];
		dist[v] = 0;
		src[v] = j + 1;
		pq.push({0, v});
	}
	while (!pq.empty()) {
		auto [d, v] = pq.top(); pq.pop();
		if (d != dist[v]) continue;
		for (auto [to, w] : adj[v]) {
			long long nd = d + w;
			if (nd < dist[to]) {
				dist[to] = nd;
				src[to] = src[v];
				contested[to] = contested[v];
				pq.push({nd, to});
			} else if (nd == dist[to]) {
				if ((src[to] != src[v] || contested[v]) && !contested[to]) {
					contested[to] = 1;
					pq.push({nd, to}); // propagate the contested flag
				}
			}
		}
	}
	for (int i = 0; i < n; i++) {
		if (i) cout << ' ';
		cout << ((dist[i] == INF || contested[i]) ? 0 : src[i]);
	}
	cout << '\n';
	return 0;
}
