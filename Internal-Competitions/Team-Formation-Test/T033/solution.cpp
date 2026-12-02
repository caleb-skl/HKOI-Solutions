// T033 Second Trip Discount Scheme: every even-numbered trip costs 4/5
// of the fare (fares are multiples of 5, so this is integral). Dijkstra
// on (town, parity of trips taken). X: town 1 -> town 2. Y: 1 -> 2 -> 1
// with the trip counter continuing, via a reverse-graph Dijkstra.
#include <bits/stdc++.h>
using namespace std;
const long long INF = (long long)4e18;

vector<long long> dijkstra(int src, const vector<vector<tuple<int, int, long long>>>& adj) {
	int n = (int)adj.size();
	vector<long long> d(n, INF);
	priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
	d[src] = 0;
	pq.push({0, src});
	while (!pq.empty()) {
		auto [du, u] = pq.top(); pq.pop();
		if (du != d[u]) continue;
		for (auto [v, _, w] : adj[u]) {
			if (d[v] > du + w) { d[v] = du + w; pq.push({d[v], v}); }
		}
	}
	return d;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	// state id: (town - 1) * 2 + parity (trips taken so far mod 2)
	int V = N * 2;
	vector<vector<tuple<int, int, long long>>> adj(V), radj(V);
	auto addEdge = [&](int u, int v, long long w) {
		adj[u].push_back({v, 0, w});
		radj[v].push_back({u, 0, w});
	};
	for (int i = 0; i < M; i++) {
		int A, B;
		long long C;
		cin >> A >> B >> C;
		int a = (A - 1) * 2, b = (B - 1) * 2;
		long long disc = C / 5 * 4;
		addEdge(a + 0, b + 1, C);    // trip from parity 0: full fare
		addEdge(a + 1, b + 0, disc); // trip from parity 1: discounted
		addEdge(b + 0, a + 1, C);
		addEdge(b + 1, a + 0, disc);
	}
	auto dA = dijkstra(0, adj); // from (town 1, parity 0)
	int t2 = (2 - 1) * 2;
	long long X = min(dA[t2], dA[t2 + 1]);
	// reverse distances to (town 1, either parity)
	vector<long long> dR(V, INF);
	{
		priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
		dR[0] = dR[1] = 0;
		pq.push({0, 0});
		pq.push({0, 1});
		while (!pq.empty()) {
			auto [du, u] = pq.top(); pq.pop();
			if (du != dR[u]) continue;
			for (auto [v, _, w] : radj[u]) {
				if (dR[v] > du + w) { dR[v] = du + w; pq.push({dR[v], v}); }
			}
		}
	}
	long long Y = min(dA[t2] + dR[t2], dA[t2 + 1] + dR[t2 + 1]);
	cout << X << "\n" << Y << "\n";
	return 0;
}
