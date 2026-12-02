// J193 Hyper Knight II: route from (X, Y, Z) to (0, 0, 0) with
// steps whose coordinate changes are a permutation of (0, +-1, +-2).
// Greedy phase: while the largest |coordinate| exceeds 20, if at
// least two coordinates are nonzero, step -2 on the largest axis
// and -1 on the second largest (the L1 norm drops by 3); if only
// one axis is nonzero, use the pair of steps (-2, +1), (-2, -1) on
// an auxiliary axis (net -4 on the axis). Bounded phase: BFS from
// the origin over the box [-28, 28]^3 gives shortest routes home
// for every point with all |coordinates| <= 20.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long X, Y, Z;
	if (!(cin >> X >> Y >> Z)) return 0;
	long long K;
	cin >> K;
	vector<array<long long, 3>> path;
	array<long long, 3> cur{X, Y, Z};
	path.push_back(cur);
	auto step = [&](long long dx, long long dy, long long dz) {
		cur[0] += dx; cur[1] += dy; cur[2] += dz;
		path.push_back(cur);
	};
	const int B = 20;
	while (true) {
		long long ax = llabs(cur[0]), ay = llabs(cur[1]), az = llabs(cur[2]);
		long long mx = max({ax, ay, az});
		if (mx <= B) break;
		int nz = (ax > 0) + (ay > 0) + (az > 0);
		if (nz >= 2) {
			// axes sorted by |value| descending
			int idx[3] = {0, 1, 2};
			sort(idx, idx + 3, [&](int a, int b) { return llabs(cur[a]) > llabs(cur[b]); });
			long long d[3] = {0, 0, 0};
			int a1 = idx[0], a2 = idx[1];
			d[a1] = cur[a1] > 0 ? -2 : 2;
			d[a2] = cur[a2] > 0 ? -1 : 1;
			step(d[0], d[1], d[2]);
		} else {
			// single nonzero axis: net -4 via an auxiliary axis
			int a = ax > 0 ? 0 : (ay > 0 ? 1 : 2);
			int aux = (a + 1) % 3;
			long long d1[3] = {0, 0, 0}, d2[3] = {0, 0, 0};
			long long s = cur[a] > 0 ? -2 : 2;
			d1[a] = s; d1[aux] = 1;
			d2[a] = s; d2[aux] = -1;
			step(d1[0], d1[1], d1[2]);
			step(d2[0], d2[1], d2[2]);
		}
	}
	// BFS from origin over the box [-28, 28]^3
	const int R = 28, W = 2 * R + 1;
	static int dist[57][57][57];
	static int par[57][57][57];
	for (int i = 0; i < W; i++) for (int j = 0; j < W; j++) for (int k = 0; k < W; k++) dist[i][j][k] = -1;
	vector<array<int, 3>> moves;
	int base[3] = {0, 1, 2};
	sort(base, base + 3);
	do {
		for (int s1 = -1; s1 <= 1; s1 += 2) for (int s2 = -1; s2 <= 1; s2 += 2) {
			array<int, 3> mv{0, 0, 0};
			mv[base[0]] = 0;
			mv[base[1]] = s1 * 1;
			mv[base[2]] = s2 * 2;
			moves.push_back(mv);
		}
	} while (next_permutation(base, base + 3));
	queue<array<int, 3>> q;
	dist[R][R][R] = 0;
	par[R][R][R] = -1;
	q.push({0, 0, 0});
	while (!q.empty()) {
		auto c = q.front(); q.pop();
		for (int mi = 0; mi < (int)moves.size(); mi++) {
			auto& mv = moves[mi];
			array<int, 3> np{c[0] + mv[0], c[1] + mv[1], c[2] + mv[2]};
			if (np[0] < -R || np[0] > R || np[1] < -R || np[1] > R || np[2] < -R || np[2] > R) continue;
			if (dist[np[0] + R][np[1] + R][np[2] + R] != -1) continue;
			dist[np[0] + R][np[1] + R][np[2] + R] = dist[c[0] + R][c[1] + R][c[2] + R] + 1;
			par[np[0] + R][np[1] + R][np[2] + R] = mi;
			q.push(np);
		}
	}
	// walk from cur to origin following BFS parents (parent move was
	// applied from the predecessor toward the point; from a point,
	// subtracting its parent move index's reverse leads toward origin:
	// dist was built outward from origin, so from point p, the next
	// point toward origin is p - moves[par[p]] ... careful: par[p] is
	// the move used to ARRIVE at p from its BFS parent, so the parent
	// is p - moves[par[p]].
	array<int, 3> p{(int)cur[0], (int)cur[1], (int)cur[2]};
	while (!(p[0] == 0 && p[1] == 0 && p[2] == 0)) {
		int mi = par[p[0] + R][p[1] + R][p[2] + R];
		auto& mv = moves[mi];
		p = {p[0] - mv[0], p[1] - mv[1], p[2] - mv[2]};
		step(p[0] - cur[0], p[1] - cur[1], p[2] - cur[2]);
	}
	cout << (path.size() - 1) << "\n";
	for (auto& pt : path) cout << pt[0] << ' ' << pt[1] << ' ' << pt[2] << "\n";
	return 0;
}
