// S224 Connectors
// Two vertex-disjoint paths on a grid: A-B (red) and P-Q (blue); a path may
// not pass through any connector cell except its own endpoints.
// Strategy:
//  * Small grids (R*C <= 34): exact DFS over A-B paths with connectivity
//    pruning (B must stay reachable; P and Q must stay connected in the
//    remaining graph), then a BFS for the P-Q path.
//  * Larger grids: a portfolio of constructive routers - BFS shortest path
//    for one pair then the other (both orders), randomised-Dijkstra
//    restarts, and Pathfinder-style negotiated congestion routing (cells
//    shared by both paths accumulate history cost until the routing is
//    congestion-free). If every method fails, output "Impossible".
// The large-grid portfolio is a heuristic: it is validated against the
// exact solver on thousands of small random grids, but unlike the exact
// solver it is not guaranteed to find a routing whenever one exists.
#include <bits/stdc++.h>
using namespace std;

int R, C;
int A, B, P, Q; // cell ids r * C + c
const int DR[4] = {-1, 1, 0, 0};
const int DC[4] = {0, 0, -1, 1};

vector<int> neighbors(int v) {
	int r = v / C, c = v % C;
	vector<int> out;
	for (int k = 0; k < 4; k++) {
		int nr = r + DR[k], nc = c + DC[k];
		if (nr >= 0 && nr < R && nc >= 0 && nc < C) out.push_back(nr * C + nc);
	}
	return out;
}

// BFS shortest path from s to t avoiding blocked cells (blocked[s], blocked[t]
// are ignored so endpoints are always allowed). Returns path incl. endpoints,
// or empty.
vector<int> bfsPath(int s, int t, const vector<char> &blocked) {
	int V = R * C;
	vector<int> parent(V, -1);
	queue<int> q;
	parent[s] = s;
	q.push(s);
	while (!q.empty()) {
		int u = q.front(); q.pop();
		if (u == t) break;
		for (int w : neighbors(u)) {
			if (parent[w] != -1) continue;
			if (blocked[w] && w != t) continue;
			parent[w] = u;
			q.push(w);
		}
	}
	if (parent[t] == -1) return {};
	vector<int> path;
	for (int v = t; ; v = parent[v]) {
		path.push_back(v);
		if (v == s) break;
	}
	reverse(path.begin(), path.end());
	return path;
}

// Dijkstra with per-cell entry costs (cost of entering a cell; endpoints free).
vector<int> dijkstraPath(int s, int t, const vector<char> &blocked,
						 const vector<double> &cellCost, mt19937 *rng) {
	int V = R * C;
	const double INF = 1e100;
	vector<double> dist(V, INF);
	vector<int> parent(V, -1);
	using pli = pair<double, int>;
	priority_queue<pli, vector<pli>, greater<pli>> pq;
	dist[s] = 0;
	pq.emplace(0, s);
	vector<int> order;
	while (!pq.empty()) {
		auto [d, u] = pq.top(); pq.pop();
		if (d > dist[u]) continue;
		if (u == t) break;
		order = neighbors(u);
		if (rng) shuffle(order.begin(), order.end(), *rng);
		for (int w : order) {
			if (blocked[w] && w != t) continue;
			double nd = d + cellCost[w];
			if (nd < dist[w]) {
				dist[w] = nd;
				parent[w] = u;
				pq.emplace(nd, w);
			}
		}
	}
	if (parent[t] == -1 && t != s) return {};
	vector<int> path;
	for (int v = t; ; v = parent[v]) {
		path.push_back(v);
		if (v == s) break;
	}
	reverse(path.begin(), path.end());
	return path;
}

// Try to route pair1 (s1-t1) with the given router-produced path, then pair2.
bool tryOrder(const vector<int> &path1, int s2, int t2, int forbid1, int forbid2,
			  vector<int> &out2) {
	vector<char> blocked(R * C, 0);
	for (int v : path1) blocked[v] = 1;
	blocked[forbid1] = 1;
	blocked[forbid2] = 1;
	blocked[s2] = 0;
	blocked[t2] = 0;
	out2 = bfsPath(s2, t2, blocked);
	return !out2.empty();
}

// ---------------- exact solver for small grids ----------------
vector<int> exactPath1, exactPath2;
vector<char> inPath;
bool exactDFS(int cur, int target) {
	if (cur == target) {
		// route pair 2 in the remaining graph
		vector<char> blocked = inPath;
		blocked[A] = 1; blocked[B] = 1;
		blocked[P] = 0; blocked[Q] = 0;
		exactPath2 = bfsPath(P, Q, blocked);
		return !exactPath2.empty();
	}
	// connectivity pruning: target reachable from cur without path cells
	{
		vector<char> blocked = inPath;
		blocked[cur] = 0;
		auto reach = bfsPath(cur, target, blocked);
		if (reach.empty()) return false;
		// P,Q connected avoiding path cells and A,B
		vector<char> blocked2 = inPath;
		blocked2[A] = 1; blocked2[B] = 1; blocked2[P] = 0; blocked2[Q] = 0;
		if (bfsPath(P, Q, blocked2).empty()) return false;
	}
	for (int w : neighbors(cur)) {
		if (inPath[w]) continue;
		if (w == P || w == Q) continue; // path 1 may not pass through blue connectors
		inPath[w] = 1;
		exactPath1.push_back(w);
		if (exactDFS(w, target)) return true;
		exactPath1.pop_back();
		inPath[w] = 0;
	}
	return false;
}
bool solveExact() {
	inPath.assign(R * C, 0);
	exactPath1 = {A};
	inPath[A] = 1;
	if (exactDFS(A, B)) return true;
	// swap roles: search P-Q paths first
	swap(A, P); swap(B, Q);
	inPath.assign(R * C, 0);
	exactPath1 = {A};
	inPath[A] = 1;
	bool ok = exactDFS(A, B);
	swap(exactPath1, exactPath2);
	swap(A, P); swap(B, Q);
	return ok;
}

// ---------------- heuristic portfolio ----------------
bool solveHeuristic2(vector<int> &res1, vector<int> &res2) {
	int V = R * C;
	mt19937 rng(12345);
	struct PairDef { int s, t, f1, f2; };
	PairDef pairs[2] = {{A, B, P, Q}, {P, Q, A, B}};
	for (int ord = 0; ord < 2; ord++) {
		int s1 = pairs[ord].s, t1 = pairs[ord].t, f1 = pairs[ord].f1, f2 = pairs[ord].f2;
		int s2 = pairs[1 - ord].s, t2 = pairs[1 - ord].t;
		vector<char> blocked1(V, 0);
		blocked1[f1] = 1; blocked1[f2] = 1;
		auto complete = [&](const vector<int> &path1) -> bool {
			if (path1.empty()) return false;
			vector<char> blocked(V, 0);
			for (int v : path1) blocked[v] = 1;
			blocked[f1] = 1; blocked[f2] = 1;
			blocked[s2] = 0; blocked[t2] = 0;
			auto p2 = bfsPath(s2, t2, blocked);
			if (p2.empty()) return false;
			if (ord == 0) { res1 = path1; res2 = p2; }
			else { res1 = p2; res2 = path1; }
			return true;
		};
		// 1) plain shortest path
		if (complete(bfsPath(s1, t1, blocked1))) return true;
		// 2) boundary-hugging: cost prefers cells on the grid boundary
		{
			vector<double> cost(V, 1.0);
			for (int v = 0; v < V; v++) {
				int r = v / C, c = v % C;
				bool bnd = (r == 0 || c == 0 || r == R - 1 || c == C - 1);
				cost[v] = bnd ? 0.6 : 1.4;
			}
			if (complete(dijkstraPath(s1, t1, blocked1, cost, nullptr))) return true;
		}
		// 3) randomised restarts
		for (int it = 0; it < 300; it++) {
			vector<double> cost(V);
			uniform_real_distribution<double> U(0.7, 1.6);
			for (int v = 0; v < V; v++) cost[v] = U(rng);
			if (complete(dijkstraPath(s1, t1, blocked1, cost, &rng))) return true;
		}
	}
	// 4) Pathfinder negotiated congestion routing
	{
		vector<double> history(V, 0.0);
		vector<int> best1, best2;
		for (int iter = 0; iter < 400; iter++) {
			vector<int> use(V, 0);
			vector<int> paths[2];
			bool allOk = true;
			for (int ord = 0; ord < 2; ord++) {
				int s = pairs[ord].s, t = pairs[ord].t;
				vector<char> blocked(V, 0);
				blocked[pairs[ord].f1] = 1; blocked[pairs[ord].f2] = 1;
				vector<double> cost(V);
				for (int v = 0; v < V; v++)
					cost[v] = 1.0 + history[v] + (use[v] > 0 ? 50.0 * use[v] : 0.0);
				paths[ord] = dijkstraPath(s, t, blocked, cost, nullptr);
				if (paths[ord].empty()) { allOk = false; break; }
				for (int v : paths[ord]) use[v]++;
			}
			if (!allOk) break;
			bool disjoint = true;
			for (int v = 0; v < V; v++) if (use[v] > 1) disjoint = false;
			if (disjoint) {
				res1 = paths[0];
				res2 = paths[1];
				return true;
			}
			for (int v = 0; v < V; v++)
				if (use[v] > 1) history[v] += 1.0 * (use[v] - 1);
		}
	}
	return false;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int ra, ca, rb, cb, rp, cp, rq, cq;
	if (!(cin >> R >> C)) return 0;
	cin >> ra >> ca >> rb >> cb;
	cin >> rp >> cp >> rq >> cq;
	--ra; --ca; --rb; --cb; --rp; --cp; --rq; --cq;
	A = ra * C + ca; B = rb * C + cb; P = rp * C + cp; Q = rq * C + cq;

	vector<int> path1, path2;
	bool ok;
	if (R * C <= 34) {
		ok = solveExact();
		if (ok) { path1 = exactPath1; path2 = exactPath2; }
	} else {
		ok = solveHeuristic2(path1, path2);
	}
	if (!ok) {
		cout << "Impossible\n";
		return 0;
	}
	cout << "Possible\n";
	cout << path1.size() << "\n";
	for (int v : path1) cout << v / C + 1 << ' ' << v % C + 1 << "\n";
	cout << path2.size() << "\n";
	for (int v : path2) cout << v / C + 1 << ' ' << v % C + 1 << "\n";
	return 0;
}
