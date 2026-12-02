// NP2211 - Holiday Plan
// A leg is feasible iff the graph distance is at most k + 1
// edges (at most k transfers). BFS from every vertex gives
// the reachability matrix. For each vertex v, precompute the
// top 3 attractions y != v (by score) with reach[1][y] and
// reach[y][v] — the candidates for the outer tour vertices
// A (relative to B) and D (relative to C). Three entries
// suffice: in an optimal tour at most two of them can be
// blocked by the other tour vertices. Then enumerate the
// middle pair (B, C) with reach[B][C] and all combinations
// of A from B's list and D from C's list, all distinct.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!freopen("holiday.in", "r", stdin)) return 0;
	freopen("holiday.out", "w", stdout);
	int n, m, k;
	if (!(cin >> n >> m >> k)) return 0;
	vector<long long> score(n, 0);
	for (int i = 1; i < n; i++) cin >> score[i];
	vector<vector<int>> adj(n);
	for (int i = 0; i < m; i++) {
		int x, y; cin >> x >> y; --x; --y;
		adj[x].push_back(y);
		adj[y].push_back(x);
	}
	int LIM = k + 1;
	vector<vector<char>> reach(n, vector<char>(n, 0));
	vector<int> dist(n), q(n);
	for (int s = 0; s < n; s++) {
		fill(dist.begin(), dist.end(), -1);
		int qh = 0, qt = 0;
		q[qt++] = s; dist[s] = 0;
		while (qh < qt) {
			int u = q[qh++];
			reach[s][u] = 1;
			if (dist[u] == LIM) continue;
			for (int v : adj[u]) if (dist[v] < 0) {
				dist[v] = dist[u] + 1;
				q[qt++] = v;
			}
		}
	}
	// top-3 candidates per vertex
	vector<array<int, 3>> cand(n);
	vector<int> candCnt(n, 0);
	vector<int> order;
	for (int i = 1; i < n; i++) order.push_back(i);
	sort(order.begin(), order.end(), [&](int a, int b) { return score[a] > score[b]; });
	for (int v = 0; v < n; v++) {
		int c = 0;
		for (int y : order) {
			if (y == v) continue;
			if (reach[0][y] && reach[y][v]) {
				cand[v][c++] = y;
				if (c == 3) break;
			}
		}
		candCnt[v] = c;
	}
	long long ans = 0;
	for (int B = 1; B < n; B++) {
		for (int C = 1; C < n; C++) {
			if (B == C || !reach[B][C]) continue;
			for (int ia = 0; ia < candCnt[B]; ia++) {
				int A = cand[B][ia];
				if (A == C) continue;
				for (int id = 0; id < candCnt[C]; id++) {
					int D = cand[C][id];
					if (D == B || D == A) continue;
					ans = max(ans, score[A] + score[B] + score[C] + score[D]);
				}
			}
		}
	}
	cout << ans << "\n";
	return 0;
}
