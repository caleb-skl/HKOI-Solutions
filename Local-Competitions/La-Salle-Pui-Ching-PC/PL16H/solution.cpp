// PL16H Pokemon GO
// Find a walk of length exactly K (K <= 10000) from A to B,
// or report Impossible. All route lengths are positive, so
// a walk of total length K uses only routes of length <= K.
// DP over (vertex, length) states with parent pointers:
// O(K * (N + M)) states and transitions.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M, K;
	if (!(cin >> N >> M >> K)) return 0;
	int A, B;
	cin >> A >> B;
	--A; --B;
	vector<vector<pair<int, int>>> adj(N);
	for (int i = 0; i < M; i++) {
		int X, Y, L;
		cin >> X >> Y >> L;
		--X; --Y;
		if (L > K) continue;
		adj[X].push_back({Y, L});
		adj[Y].push_back({X, L});
	}
	// prev[v][l] = previous vertex on a walk of length l ending at v, or -1
	vector<vector<int>> prev(N, vector<int>(K + 1, -1));
	vector<char> cur(N, 0), nxt(N, 0);
	// BFS by length layers using bitset-like sweeps per exact length:
	// reach[l][v] computed iteratively; store only parent per (v, l).
	vector<vector<char>> reach(K + 1, vector<char>(N, 0));
	reach[0][A] = 1;
	for (int l = 0; l <= K; l++) {
		for (int v = 0; v < N; v++) if (reach[l][v]) {
			for (auto [to, w] : adj[v]) {
				int nl = l + w;
				if (nl > K || reach[nl][to]) continue;
				reach[nl][to] = 1;
				prev[to][nl] = v;
			}
		}
	}
	if (!reach[K][B]) {
		cout << "Impossible\n";
		return 0;
	}
	vector<int> walk;
	int v = B, l = K;
	walk.push_back(v);
	while (l > 0) {
		int p = prev[v][l];
		// find the edge length used
		int w = -1;
		for (auto [to, len] : adj[p]) if (to == v && l - len >= 0 && reach[l - len][p]) { /* candidate */ }
		// recompute w by scanning edges p->v with reach[l-len][p] and prev consistency:
		for (auto [to, len] : adj[p]) {
			if (to == v && prev[v][l] == p && l - len >= 0) { w = len; break; }
		}
		l -= w;
		v = p;
		walk.push_back(v);
	}
	reverse(walk.begin(), walk.end());
	for (size_t i = 0; i < walk.size(); i++) {
		if (i) cout << ' ';
		cout << walk[i] + 1;
	}
	cout << "\n";
	return 0;
}
