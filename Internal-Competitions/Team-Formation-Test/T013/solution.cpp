// T013 OIMan: minimum time to reach and destroy VIRUS. Dijkstra over
// (cell, batteries used, S-form energy left, destroyed-monster mask).
// H-form cannot enter a live monster's cell; entering a monster or the
// VIRUS cell in S-form destroys it; energy decreases by 1 per move and
// the form reverts when it reaches 0 (entering with 1 minute left is
// safe). Transformation costs 0 time and one battery. Destroyed
// monsters stay destroyed (the mask is tracked when there are at most
// 12 monsters; with more, monster cells stay H-form-deadly, a
// documented simplification).
#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int B, T, N;
	if (!(cin >> B >> T)) return 0;
	if (!(cin >> N)) return 0;
	vector<string> g(N);
	for (int i = 0; i < N; i++) cin >> g[i];
	int sr = -1, sc = -1, vr = -1, vc = -1;
	vector<vector<int>> mid(N, vector<int>(N, -1));
	int mc = 0;
	for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) {
		if (g[i][j] == 'O') { sr = i; sc = j; }
		if (g[i][j] == 'V') { vr = i; vc = j; }
		if (g[i][j] == 'M') mid[i][j] = mc++;
	}
	bool useMask = mc <= 12;
	int masks = useMask ? (1 << mc) : 1;
	// state: r, c, bu (0..B), e (0..T), mask
	auto idx = [&](int r, int c, int bu, int e, int mask) {
		return ((((r * N + c) * (B + 1) + bu) * (T + 1) + e) * masks + mask);
	};
	int total = N * N * (B + 1) * (T + 1) * masks;
	vector<int> dist(total, INF);
	using Node = tuple<int, int, int, int, int, int>; // (d, r, c, bu, e, mask)
	priority_queue<Node, vector<Node>, greater<Node>> pq;
	dist[idx(sr, sc, 0, 0, 0)] = 0;
	pq.push({0, sr, sc, 0, 0, 0});
	const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
	while (!pq.empty()) {
		auto [d, r, c, bu, e, mask] = pq.top(); pq.pop();
		if (d != dist[idx(r, c, bu, e, mask)]) continue;
		// transform (0 time, one battery), only from H-form
		if (e == 0 && bu < B) {
			if (r == vr && c == vc) { cout << d << "\n"; return 0; } // transforms on VIRUS: destroyed
			int id2 = idx(r, c, bu + 1, T, mask);
			if (d < dist[id2]) { dist[id2] = d; pq.push({d, r, c, bu + 1, T, mask}); }
		}
		for (int dir = 0; dir < 4; dir++) {
			int nr = r + dr[dir], nc = c + dc[dir];
			if (nr < 0 || nr >= N || nc < 0 || nc >= N || g[nr][nc] == 'W') continue;
			if (e > 0) { // S-form move
				if (nr == vr && nc == vc) { cout << d + 1 << "\n"; return 0; }
				int nmask = mask;
				if (useMask && mid[nr][nc] >= 0) nmask |= (1 << mid[nr][nc]);
				int id2 = idx(nr, nc, bu, e - 1, nmask);
				if (d + 1 < dist[id2]) { dist[id2] = d + 1; pq.push({d + 1, nr, nc, bu, e - 1, nmask}); }
			} else { // H-form move: live monsters are deadly; VIRUS cell is enterable but not destroyed
				if (mid[nr][nc] >= 0) {
					bool dead = useMask && (mask & (1 << mid[nr][nc]));
					if (!dead) continue;
				}
				int id2 = idx(nr, nc, bu, 0, mask);
				if (d + 1 < dist[id2]) { dist[id2] = d + 1; pq.push({d + 1, nr, nc, bu, 0, mask}); }
			}
		}
	}
	cout << -1 << "\n"; // statement guarantees a safe route exists
	return 0;
}
