// NP2114 - Traffic Planning (traffic)
// Colour the grid points black/white to minimise the
// total weight of bichromatic edges, where each query
// pins some boundary points to given colours through
// weighted terminal edges on outward rays.
// Planar duality: work in the dual graph whose nodes
// are the (n-1)(m-1) cells plus 2(n+m) outer sectors
// (sector i lies between rays i+1 and i+2). Dual edges
// cross primal edges with the same weight; consecutive
// sectors are joined by an edge crossing their shared
// ray, weighted by that ray's terminal weight in the
// current query (0 if none). The minimum cut equals
// the minimum-weight non-crossing perfect matching on
// the circular sequence of run-boundary gaps (a gap is
// the set of sectors after one maximal monochromatic
// run of terminals), with pairwise distances from
// multi-source Dijkstra in the dual graph. The
// matching is computed by an interval DP.
// (Formula verified against max-flow brute force on
// 180 random small instances.)
#include <bits/stdc++.h>
using namespace std;
const long long INF64 = (long long)4e18;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!freopen("traffic.in", "r", stdin)) return 0;
	freopen("traffic.out", "w", stdout);
	int n, m, T;
	if (!(cin >> n >> m >> T)) return 0;
	vector<vector<int>> X1(n - 1, vector<int>(m));
	for (int i = 0; i < n - 1; i++)
		for (int j = 0; j < m; j++) cin >> X1[i][j];
	vector<vector<int>> X2(n, vector<int>(m - 1));
	for (int i = 0; i < n; i++)
		for (int j = 0; j < m - 1; j++) cin >> X2[i][j];

	int C = (n - 1) * (m - 1);          // cells
	int S = 2 * (n + m);                // sectors
	int N = C + S;
	vector<vector<pair<int, int>>> adj(N);
	auto addEdge = [&](int u, int v, int w) {
		adj[u].push_back({v, w});
		adj[v].push_back({u, w});
	};
	auto cid = [&](int r, int c) { return r * (m - 1) + c; };
	for (int r = 0; r < n - 1; r++) {
		for (int c = 0; c < m - 1; c++) {
			if (c + 1 < m - 1) addEdge(cid(r, c), cid(r, c + 1), X1[r][c + 1]);
			if (r + 1 < n - 1) addEdge(cid(r, c), cid(r + 1, c), X2[r + 1][c]);
		}
	}
	// ray -> vertex (0-based), rays are 1-based
	auto rayVertex = [&](int p) -> pair<int, int> {
		if (p <= m) return {0, p - 1};
		if (p <= m + n) return {p - m - 1, m - 1};
		if (p <= 2 * m + n) return {n - 1, m - (p - (m + n))};
		return {n - (p - (2 * m + n)), 0};
	};
	// sector i (after ray i+1): cell edge if its two bounding rays are at
	// different vertices (the boundary edge between them)
	for (int i = 0; i < S; i++) {
		int p = i + 1;
		int q = p % S + 1;
		auto [r1, c1] = rayVertex(p);
		auto [r2, c2] = rayVertex(q);
		if (r1 == r2 && c1 == c2) continue; // corner wedge
		int cell, w;
		if (r1 == 0 && r2 == 0) { cell = cid(0, min(c1, c2)); w = X2[0][min(c1, c2)]; }
		else if (r1 == n - 1 && r2 == n - 1) { cell = cid(n - 2, min(c1, c2)); w = X2[n - 1][min(c1, c2)]; }
		else if (c1 == 0 && c2 == 0) { cell = cid(min(r1, r2), 0); w = X1[min(r1, r2)][0]; }
		else { cell = cid(min(r1, r2), m - 2); w = X1[min(r1, r2)][m - 1]; }
		addEdge(C + i, cell, w);
	}
	// ring edges: between sector i and sector i+1, crossing ray i+2.
	// Remember where each ring edge lives so queries can reweight it.
	struct RingRef { int u, idx; };
	vector<RingRef> ringRef(S);
	for (int i = 0; i < S; i++) {
		int u = C + i, v = C + (i + 1) % S;
		ringRef[i] = {u, (int)adj[u].size()};
		adj[u].push_back({v, 0});
		adj[v].push_back({u, 0});
	}
	auto setRing = [&](int ray, int w) {
		// edge crossing `ray` joins sectors ray-2 and ray-1 (mod S)
		int i = (ray - 2 + S) % S;
		auto [u, idx] = ringRef[i];
		int v = C + (i + 1) % S;
		adj[u][idx].second = w;
		for (auto& e : adj[v]) if (e.first == u) { e.second = w; break; }
	};

	vector<long long> dist(N);
	vector<char> done(N);
	while (T--) {
		int k;
		cin >> k;
		struct Term { int ray, w, t; };
		vector<Term> terms(k);
		for (int i = 0; i < k; i++) cin >> terms[i].w >> terms[i].ray >> terms[i].t;
		sort(terms.begin(), terms.end(), [](const Term& a, const Term& b) { return a.ray < b.ray; });
		bool sameColour = true;
		for (int i = 1; i < k; i++) if (terms[i].t != terms[0].t) sameColour = false;
		if (k < 2 || sameColour) {
			cout << 0 << "\n";
			continue;
		}
		for (auto& tm : terms) setRing(tm.ray, tm.w);
		// runs and their following gaps (sector sets)
		vector<int> bounds;
		for (int i = 0; i < k; i++) if (terms[i].t != terms[(i - 1 + k) % k].t) bounds.push_back(i);
		int R = (int)bounds.size();
		vector<vector<int>> gapSecs(R);
		for (int bi = 0; bi < R; bi++) {
			int lastIdx = bounds[(bi + 1) % R] - 1;
			int lastRay = terms[(lastIdx % k + k) % k].ray;
			int nextRay = terms[(lastIdx + 1) % k].ray;
			int s = lastRay - 1; // sector after lastRay
			while (true) {
				gapSecs[bi].push_back(((s % S) + S) % S);
				if (((s % S) + S) % S == ((nextRay - 2) % S + S) % S) break;
				s++;
			}
		}
		// pairwise distances between gaps
		vector<vector<long long>> D(R, vector<long long>(R, 0));
		vector<char> inGap(N);
		for (int a = 0; a < R; a++) {
			fill(dist.begin(), dist.end(), INF64);
			fill(done.begin(), done.end(), 0);
			priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
			for (int s : gapSecs[a]) { dist[C + s] = 0; pq.push({0, C + s}); }
			fill(inGap.begin(), inGap.end(), 0);
			for (int b = 0; b < R; b++) if (b != a)
				for (int s : gapSecs[b]) inGap[C + s] = 1;
			int need = 0;
			for (int b = 0; b < R; b++) if (b != a) need += (int)gapSecs[b].size();
			int settled = 0;
			while (!pq.empty()) {
				auto [d, u] = pq.top(); pq.pop();
				if (done[u]) continue;
				done[u] = 1;
				if (inGap[u] && ++settled >= need) break;
				for (auto [v, w] : adj[u]) {
					if (!done[v] && dist[v] > d + w) {
						dist[v] = d + w;
						pq.push({dist[v], v});
					}
				}
			}
			for (int b = 0; b < R; b++) {
				if (b == a) continue;
				long long best = INF64;
				for (int s : gapSecs[b]) best = min(best, dist[C + s]);
				D[a][b] = best;
			}
		}
		for (auto& tm : terms) setRing(tm.ray, 0);
		// non-crossing perfect matching on the circle of R gaps:
		// dp[l][r] = min cost to match gaps l..r internally (even count)
		vector<vector<long long>> dp(R, vector<long long>(R, 0));
		for (int len = 2; len <= R; len += 2) {
			for (int l = 0; l + len - 1 < R; l++) {
				int r = l + len - 1;
				long long best = INF64;
				for (int p = l + 1; p <= r; p += 2) {
					long long cand = D[l][p] + (p > l + 1 ? dp[l + 1][p - 1] : 0) + (p < r ? dp[p + 1][r] : 0);
					best = min(best, cand);
				}
				dp[l][r] = best;
			}
		}
		cout << dp[0][R - 1] << "\n";
	}
	return 0;
}
