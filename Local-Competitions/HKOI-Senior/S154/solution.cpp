// S154 Monster Arena
// The wave's path (the '#' cells) must be traversed by a single walk
// that enters from an edge, turns only at mirrors (all of one
// orientation), and leaves the arena, visiting every '#' cell. In the
// generic case the '#' cells induce a simple path: the traversal order
// is forced, every turn needs a mirror of the same orientation, and the
// entry/exit cells may add one mirror each. A pure cycle is also
// possible: the wave enters at a border cell of the cycle, loops once,
// and exits through the same cell, whose mirror behaviour must be
// consistent across both passes. Anything else (branches, degree >= 3,
// disconnected, a cycle with no border cell) is impossible.
#include <bits/stdc++.h>
using namespace std;
// directions: 0=N, 1=S, 2=W, 3=E
const int DR[4] = {-1, 1, 0, 0};
const int DC[4] = {0, 0, -1, 1};
static int reflectSlash(int d) { // '/': N<->E, S<->W
	switch (d) { case 0: return 3; case 3: return 0; case 1: return 2; default: return 1; }
}
static int reflectBack(int d) { // '\': N<->W, S<->E
	switch (d) { case 0: return 2; case 2: return 0; case 1: return 3; default: return 1; }
}
static int refl(int sigma, int d) { return sigma == 0 ? reflectSlash(d) : reflectBack(d); }

int N;
vector<string> g;
static bool isHash(int r, int c) {
	return r >= 0 && r < N && c >= 0 && c < N && g[r][c] == '#';
}
static int dirBetween(int r1, int c1, int r2, int c2) {
	for (int d = 0; d < 4; d++) if (r1 + DR[d] == r2 && c1 + DC[d] == c2) return d;
	return -1;
}
static bool outside(int r, int c, int d) { // stepping from (r,c) in direction d leaves the grid
	return !isHash(r + DR[d], c + DC[d]) && (r + DR[d] < 0 || r + DR[d] >= N || c + DC[d] < 0 || c + DC[d] >= N);
}
static vector<int> borderSides(int r, int c) { // entry headings: direction of travel when entering from that side
	vector<int> v;
	if (r == 0) v.push_back(1);     // from north, heading S
	if (r == N - 1) v.push_back(0); // from south, heading N
	if (c == 0) v.push_back(3);     // from west, heading E
	if (c == N - 1) v.push_back(2); // from east, heading W
	return v;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!(cin >> N)) return 0;
	g.resize(N);
	for (int i = 0; i < N; i++) cin >> g[i];
	vector<pair<int,int>> cells;
	vector<vector<int>> idx(N, vector<int>(N, -1));
	for (int i = 0; i < N; i++)
		for (int j = 0; j < N; j++)
			if (g[i][j] == '#') { idx[i][j] = (int)cells.size(); cells.emplace_back(i, j); }
	int K = cells.size();
	auto impossible = []() { cout << "Impossible\n"; return 0; };
	if (K == 0) return impossible();
	if (K == 1) {
		int r = cells[0].first, c = cells[0].second;
		char m = 0;
		if (r == 0 && c == 0) m = '/';
		else if (r == 0 && c == N - 1) m = '\\';
		else if (r == N - 1 && c == 0) m = '\\';
		else if (r == N - 1 && c == N - 1) m = '/';
		if (!m) return impossible();
		vector<string> out(N, string(N, '.'));
		out[r][c] = m;
		for (auto &row : out) cout << row << "\n";
		return 0;
	}
	// neighbours within the '#' set
	vector<vector<int>> nbr(K);
	vector<int> deg(K, 0);
	for (int i = 0; i < K; i++) {
		auto [r, c] = cells[i];
		for (int d = 0; d < 4; d++) {
			int nr = r + DR[d], nc = c + DC[d];
			if (isHash(nr, nc)) nbr[i].push_back(idx[nr][nc]);
		}
		deg[i] = (int)nbr[i].size();
	}
	// connectivity
	{
		vector<int> vis(K, 0);
		queue<int> q; q.push(0); vis[0] = 1; int cnt = 0;
		while (!q.empty()) { int u = q.front(); q.pop(); cnt++; for (int v : nbr[u]) if (!vis[v]) { vis[v] = 1; q.push(v); } }
		if (cnt != K) return impossible();
	}
	int mx = *max_element(deg.begin(), deg.end());
	if (mx > 2) return impossible();
	vector<int> endpoints;
	for (int i = 0; i < K; i++) if (deg[i] == 1) endpoints.push_back(i);

	struct Sol { int mirrors; vector<pair<int,int>> at; int sigma; };
	vector<Sol> sols;

	if ((int)endpoints.size() == 2) {
		int A = endpoints[0], B = endpoints[1];
		// endpoints must be on the border (the wave enters/leaves there)
		if (!borderSides(cells[A].first, cells[A].second).empty() &&
		    !borderSides(cells[B].first, cells[B].second).empty()) {
			// forced order A -> ... -> B
			vector<int> order;
			{
				int prev = -1, cur = A;
				while (true) {
					order.push_back(cur);
					if (cur == B) break;
					int nxt = -1;
					for (int v : nbr[cur]) if (v != prev) nxt = v;
					prev = cur; cur = nxt;
				}
			}
			int L = order.size();
			for (int sigma = 0; sigma < 2; sigma++) {
				// internal mirrors (same for every entry/exit choice)
				vector<pair<int,int>> internal;
				bool ok = true;
				for (int i = 1; i + 1 < L; i++) {
					auto [pr, pc] = cells[order[i - 1]];
					auto [r, c] = cells[order[i]];
					auto [nr, nc] = cells[order[i + 1]];
					int din = dirBetween(pr, pc, r, c);
					int dout = dirBetween(r, c, nr, nc);
					if (dout == din) continue;
					if (refl(sigma, din) == dout) internal.emplace_back(r, c);
					else { ok = false; break; }
				}
				if (!ok) continue;
				auto [ar, ac] = cells[A];
				auto [br, bc] = cells[B];
				int firstDir = dirBetween(ar, ac, cells[order[1]].first, cells[order[1]].second);
				int lastDir = dirBetween(cells[order[L - 2]].first, cells[order[L - 2]].second, br, bc);
				// entry options at A
				vector<int> entryCost;
				for (int d0 : borderSides(ar, ac)) {
					if (d0 == firstDir) entryCost.push_back(0);
					else if (refl(sigma, d0) == firstDir) entryCost.push_back(1);
				}
				// exit options at B
				vector<int> exitCost;
				if (outside(br, bc, lastDir)) exitCost.push_back(0);
				{
					int e = refl(sigma, lastDir);
					if (outside(br, bc, e)) exitCost.push_back(1);
				}
				if (entryCost.empty() || exitCost.empty()) continue;
				int best = INT_MAX; pair<int,int> add[2]; int addN = 0;
				for (int ec : entryCost) for (int xc : exitCost) best = min(best, ec + xc);
				Sol s; s.sigma = sigma; s.at = internal;
				for (int ec : entryCost) for (int xc : exitCost) if (ec + xc == best) {
					if (ec) s.at.emplace_back(ar, ac);
					if (xc) s.at.emplace_back(br, bc);
					goto done;
				}
				done:
				s.mirrors = (int)s.at.size();
				sols.push_back(s);
			}
		}
	} else if (endpoints.empty()) {
		// pure cycle: enter at a border cell, loop, exit through it
		for (int e = 0; e < K; e++) {
			auto [er, ec] = cells[e];
			auto sides = borderSides(er, ec);
			if (sides.empty()) continue;
			for (int sigma = 0; sigma < 2; sigma++) {
				for (int d0 : sides) {
					for (int first : nbr[e]) {
						int fd = dirBetween(er, ec, cells[first].first, cells[first].second);
						int m1; // mirror at e on pass 1: 0 none, 1 mirror
						if (fd == d0) m1 = 0;
						else if (refl(sigma, d0) == fd) m1 = 1;
						else continue;
						// traverse the cycle
						vector<pair<int,int>> internal;
						bool ok = true;
						int prev = e, cur = first, lastDir = fd;
						while (cur != e) {
							int nxt = nbr[cur][0] == prev ? nbr[cur][1] : nbr[cur][0];
							auto [r, c] = cells[cur];
							int din = dirBetween(cells[prev].first, cells[prev].second, r, c);
							int dout = dirBetween(r, c, cells[nxt].first, cells[nxt].second);
							if (dout != din) {
								if (refl(sigma, din) == dout) internal.emplace_back(r, c);
								else { ok = false; break; }
							}
							lastDir = dout;
							prev = cur; cur = nxt;
						}
						if (!ok) continue;
						// back at e with heading lastDir; must exit, and the
						// exit pass must agree with pass 1 on the mirror at e
						bool exitOk = false;
						if (m1 == 0 && outside(er, ec, lastDir)) exitOk = true;
						if (m1 == 1 && outside(er, ec, refl(sigma, lastDir))) exitOk = true;
						if (!exitOk) continue;
						Sol s; s.sigma = sigma; s.at = internal;
						if (m1 == 1) s.at.emplace_back(er, ec);
						s.mirrors = (int)s.at.size();
						sols.push_back(s);
					}
				}
			}
		}
	}
	if (sols.empty()) return impossible();
	auto best = min_element(sols.begin(), sols.end(), [](const Sol& a, const Sol& b) { return a.mirrors < b.mirrors; });
	vector<string> out(N, string(N, '.'));
	char mc = best->sigma == 0 ? '/' : '\\';
	for (auto &p : best->at) out[p.first][p.second] = mc;
	for (auto &row : out) cout << row << "\n";
	return 0;
}
