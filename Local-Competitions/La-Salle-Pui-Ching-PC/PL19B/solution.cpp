// PL19B - Blokus Duo
// In a legal final position, two pieces of the same colour never
// share an edge, so the edge-connected components of each colour
// are exactly the pieces that were placed. Order each colour's
// pieces by BFS over the corner-adjacency graph (two pieces are
// adjacent when a cell of one is diagonally next to a cell of
// the other), starting from the piece covering the colour's
// start cell ((5, 5) for P, (10, 10) for O): every later piece
// then touches a corner of an earlier same-colour piece, and the
// no-edge rule is automatic. Interleave the two orders
// P, O, P, O, ...; when one colour runs out it has surrendered
// and the other colour's remaining pieces follow.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	const int SZ = 14;
	vector<string> g(SZ);
	for (int i = 0; i < SZ; i++) if (!(cin >> g[i])) return 0;
	struct Comp { char colour; vector<pair<int, int>> cells; };
	vector<Comp> comps;
	vector<vector<int>> compId(SZ, vector<int>(SZ, -1));
	const int dr4[4] = {-1, 1, 0, 0}, dc4[4] = {0, 0, -1, 1};
	for (int r = 0; r < SZ; r++) {
		for (int c = 0; c < SZ; c++) {
			if (g[r][c] == '.' || compId[r][c] != -1) continue;
			int id = (int)comps.size();
			Comp comp; comp.colour = g[r][c];
			queue<pair<int, int>> q;
			q.push({r, c}); compId[r][c] = id;
			while (!q.empty()) {
				auto [cr, cc] = q.front(); q.pop();
				comp.cells.push_back({cr, cc});
				for (int d = 0; d < 4; d++) {
					int nr = cr + dr4[d], nc = cc + dc4[d];
					if (nr < 0 || nr >= SZ || nc < 0 || nc >= SZ) continue;
					if (g[nr][nc] != comp.colour || compId[nr][nc] != -1) continue;
					compId[nr][nc] = id;
					q.push({nr, nc});
				}
			}
			comps.push_back(move(comp));
		}
	}
	int C = comps.size();
	// Corner adjacency between same-colour components.
	vector<vector<int>> adj(C);
	vector<vector<char>> seen(C, vector<char>(C, 0));
	const int drd[4] = {-1, -1, 1, 1}, dcd[4] = {-1, 1, -1, 1};
	for (int id = 0; id < C; id++) {
		for (auto& cell : comps[id].cells) {
			for (int d = 0; d < 4; d++) {
				int nr = cell.first + drd[d], nc = cell.second + dcd[d];
				if (nr < 0 || nr >= SZ || nc < 0 || nc >= SZ) continue;
				int other = compId[nr][nc];
				if (other < 0 || other == id) continue;
				if (comps[other].colour != comps[id].colour) continue;
				if (!seen[id][other]) {
					seen[id][other] = seen[other][id] = 1;
					adj[id].push_back(other);
					adj[other].push_back(id);
				}
			}
		}
	}
	auto orderFor = [&](char colour, pair<int, int> start) {
		int startId = compId[start.first][start.second];
		vector<int> order;
		vector<char> vis(C, 0);
		queue<int> q;
		q.push(startId); vis[startId] = 1;
		while (!q.empty()) {
			int u = q.front(); q.pop();
			order.push_back(u);
			for (int v : adj[u]) if (!vis[v]) { vis[v] = 1; q.push(v); }
		}
		// Should not happen for a valid end position; append any
		// leftovers so the output still covers the board.
		for (int id = 0; id < C; id++)
			if (comps[id].colour == colour && !vis[id]) order.push_back(id);
		return order;
	};
	vector<int> ordP = orderFor('P', {4, 4});   // (5, 5)
	vector<int> ordO = orderFor('O', {9, 9});   // (10, 10)
	vector<int> moves;
	size_t ip = 0, io = 0;
	while (ip < ordP.size() || io < ordO.size()) {
		if (ip < ordP.size()) moves.push_back(ordP[ip++]);
		if (io < ordO.size()) moves.push_back(ordO[io++]);
		// If one colour is exhausted the loop naturally emits the
		// other's remaining pieces consecutively (surrender).
		if (ip >= ordP.size() && io < ordO.size()) {
			while (io < ordO.size()) moves.push_back(ordO[io++]);
		}
		if (io >= ordO.size() && ip < ordP.size()) {
			while (ip < ordP.size()) moves.push_back(ordP[ip++]);
		}
	}
	cout << moves.size() << "\n";
	for (int id : moves) {
		cout << comps[id].colour << ' ' << comps[id].cells.size();
		for (auto& cell : comps[id].cells)
			cout << ' ' << cell.first + 1 << ' ' << cell.second + 1;
		cout << "\n";
	}
	return 0;
}
