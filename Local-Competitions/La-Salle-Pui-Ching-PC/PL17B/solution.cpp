// PL17B Bacteria Experiment
// One hour replaces the graph by its square (all distance-2
// pairs become edges), so after t hours the edges are exactly
// the pairs at original distance <= 2^t (induction: distance
// in the squared graph is ceil(dist / 2)). The graph is
// complete iff 2^t >= the tree's diameter, so the answer is
// ceil(log2(diameter)) - 0 when the tree is already complete.
// Diameter by two iterative DFS sweeps, O(N).
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<vector<int>> adj(N + 1);
	for (int i = 0; i < N - 1; i++) {
		int u, v; cin >> u >> v;
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	auto farthest = [&](int src, long long &distOut) {
		vector<int> dist(N + 1, -1);
		vector<int> stack = {src};
		dist[src] = 0;
		int far = src;
		while (!stack.empty()) {
			int u = stack.back(); stack.pop_back();
			if (dist[u] > dist[far]) far = u;
			for (int v : adj[u]) if (dist[v] < 0) {
				dist[v] = dist[u] + 1;
				stack.push_back(v);
			}
		}
		distOut = dist[far];
		return far;
	};
	long long d1, diam;
	int a = farthest(1, d1);
	int b = farthest(a, diam);
	(void)b;
	long long t = 0, p = 1;
	while (p < diam) { p *= 2; t++; }
	cout << t << "\n";
	return 0;
}
