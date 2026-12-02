#include <bits/stdc++.h>
using namespace std;

// Hamiltonian path on a band of consecutive rows [r0, r1] of the triangular
// grid (row r has cells (r,1)..(r,r)), avoiding trap cells.
// Exit modes: 0 = a specific cell, 1 = anywhere, 2 = any cell of the
// bottom row (used to chain into the next band).
// DFS with Warnsdorff ordering, O(1) incremental degree pruning and
// periodic connectivity pruning.
struct BandSolver {
	int r0, r1;
	vector<vector<char>> blocked;
	vector<pair<int,int>> path;
	long long nodes = 0, nodeCap = 0;
	vector<pair<int,int>> cell;
	vector<vector<int>> adj;
	vector<int> idOf;
	int W = 0;
	vector<char> vis;
	vector<int> deg;
	vector<int> stamp;
	int stampCur = 0;
	int V = 0;
	int exitMode = 1;
	int exitIdx = -1;
	set<int> deg0Set, deg1Set;

	int idx(int r, int c) const { return idOf[r * W + c]; }
	void bucketErase(int i) {
		if (deg[i] == 0) deg0Set.erase(i);
		else if (deg[i] == 1) deg1Set.erase(i);
	}
	void bucketInsert(int i) {
		if (deg[i] == 0) deg0Set.insert(i);
		else if (deg[i] == 1) deg1Set.insert(i);
	}
	void changeDeg(int w, int delta) {
		bucketErase(w);
		deg[w] += delta;
		bucketInsert(w);
	}
	void buildGraph() {
		W = r1 + 2;
		idOf.assign((r1 + 2) * W, -1);
		cell.clear();
		for (int r = r0; r <= r1; r++)
			for (int c = 1; c <= r; c++)
				if (!blocked[r][c]) { idOf[r * W + c] = (int)cell.size(); cell.emplace_back(r, c); }
		V = cell.size();
		adj.assign(V, {});
		const int dr[6] = {0, 0, -1, -1, 1, 1};
		const int dc[6] = {-1, 1, -1, 0, 0, 1};
		for (int i = 0; i < V; i++) {
			auto [r, c] = cell[i];
			for (int k = 0; k < 6; k++) {
				int nr = r + dr[k], nc = c + dc[k];
				if (nr < r0 || nr > r1 || nc < 1 || nc > nr) continue;
				int j = idOf[nr * W + nc];
				if (j >= 0) adj[i].push_back(j);
			}
		}
		vis.assign(V, 0);
		deg.resize(V);
		deg0Set.clear(); deg1Set.clear();
		for (int i = 0; i < V; i++) { deg[i] = (int)adj[i].size(); bucketInsert(i); }
		stamp.assign(V, 0);
	}
	bool adjacentTo(int i, int head) const {
		for (int w : adj[i]) if (w == head) return true;
		return false;
	}
	bool exitAccept(int u) const {
		if (exitMode == 0) return u == exitIdx;
		if (exitMode == 2) return cell[u].first == r1;
		return true;
	}
	bool pruneCheck(int head, int remaining) {
		int forced = 0, forcedCell = -1;
		if (!deg0Set.empty()) {
			if ((int)deg0Set.size() > 1) return true;
			int z = *deg0Set.begin();
			if (!adjacentTo(z, head) || remaining > 1) return true;
			forced++; forcedCell = z;
		}
		int d1 = 0, d1Cell = -1;
		for (int w : deg1Set) {
			if (!adjacentTo(w, head)) { d1++; d1Cell = w; if (d1 > 1) return true; }
		}
		forced += d1;
		if (d1Cell != -1) forcedCell = d1Cell;
		if (forced > 1) return true;
		if (forced == 1) {
			if (exitMode == 0 && forcedCell != exitIdx) return true;
			if (exitMode == 2 && cell[forcedCell].first != r1) return true;
		}
		return false;
	}
	vector<int> bfsStack;
	// Local cut test: the only way the reachable set can split on this move
	// is the previous head becoming a cut vertex, so check that all of the
	// previous head's unvisited neighbours are still connected through the
	// unvisited cells plus the new head. Bounded BFS: if it grows past the
	// cap the position is assumed connected (a pruning opportunity is
	// skipped, never a wrong verdict); if it finishes, the verdict is exact.
	bool localCutOK(int head) {
		if (path.size() < 2) return true;
		int prev = idx(path[path.size() - 2].first, path[path.size() - 2].second);
		++stampCur;
		int targets = 0;
		for (int w : adj[prev]) if (!vis[w]) targets++;
		if (targets <= 1) return true;
		int found = 0, steps = 0;
		const int LIMIT = 200;
		bfsStack.clear();
		bfsStack.push_back(head);
		stamp[head] = stampCur;
		while (!bfsStack.empty()) {
			int u = bfsStack.back(); bfsStack.pop_back();
			if (++steps > LIMIT) return true;
			for (int w : adj[u]) {
				if (vis[w] || stamp[w] == stampCur) continue;
				stamp[w] = stampCur;
				bfsStack.push_back(w);
			}
		}
		for (int w : adj[prev]) if (!vis[w] && stamp[w] == stampCur) found++;
		return found == targets;
	}
	// Full connectivity of the unvisited cells (exact, expensive; used as a
	// periodic safety net).
	bool connectedOK(int head, int remaining) {
		++stampCur;
		int got = 0, steps = 0;
		const int LIMIT = INT_MAX;
		bfsStack.clear();
		for (int w : adj[head]) if (!vis[w] && stamp[w] != stampCur) { stamp[w] = stampCur; bfsStack.push_back(w); }
		while (!bfsStack.empty()) {
			int u = bfsStack.back(); bfsStack.pop_back();
			got++;
			if (++steps > LIMIT) return true;
			for (int w : adj[u]) if (!vis[w] && stamp[w] != stampCur) { stamp[w] = stampCur; bfsStack.push_back(w); }
		}
		return got == remaining;
	}
	bool dfs(int u) {
		if (++nodes > nodeCap) return false;
		vis[u] = 1;
		path.push_back(cell[u]);
		bucketErase(u);
		for (int w : adj[u]) if (!vis[w]) changeDeg(w, -1);
		int remaining = V - (int)path.size();
		bool ok = false;
		if (remaining == 0) {
			ok = exitAccept(u);
		} else if (!pruneCheck(u, remaining) && localCutOK(u) && (nodes % 256 != 0 || connectedOK(u, remaining))) {
			int cand[6]; int cn = 0;
			for (int w : adj[u]) if (!vis[w]) cand[cn++] = w;
			sort(cand, cand + cn, [&](int a, int b) { return deg[a] < deg[b]; });
			for (int i = 0; i < cn && !ok; i++) ok = dfs(cand[i]);
		}
		if (ok) return true;
		for (int w : adj[u]) if (!vis[w]) changeDeg(w, +1);
		vis[u] = 0;
		path.pop_back();
		deg[u] = 0;
		for (int w : adj[u]) if (!vis[w]) deg[u]++;
		bucketInsert(u);
		return false;
	}
	// exit: (-1,-1) anywhere; (-2,-2) any bottom-row cell; else a specific cell
	bool solve(pair<int,int> start, pair<int,int> exit) {
		buildGraph();
		if (exit.first == -1) exitMode = 1;
		else if (exit.first == -2) exitMode = 2;
		else { exitMode = 0; exitIdx = idx(exit.first, exit.second); }
		int s = idx(start.first, start.second);
		if (s < 0) return false;
		nodeCap = max(400000LL, 80LL * V);
		nodes = 0;
		path.clear();
		return dfs(s);
	}
};

int N;
vector<vector<char>> trapG;
vector<pair<int,int>> answer;
long long bandAttempts = 0;

int bandDeg(int r0, int r1, int r, int c) {
	int d = 0;
	if (c > 1 && !trapG[r][c - 1]) d++;
	if (c < r && !trapG[r][c + 1]) d++;
	if (r > r0) {
		if (c - 1 >= 1 && !trapG[r - 1][c - 1]) d++;
		if (c <= r - 1 && !trapG[r - 1][c]) d++;
	}
	if (r < r1) {
		if (!trapG[r + 1][c]) d++;
		if (!trapG[r + 1][c + 1]) d++;
	}
	return d;
}

// Solve bands from row r to N; prevEnd is the last cell of the previous
// band ((-1,-1) at the very beginning). Backtracks over band heights and
// start choices; each band's end is free within its bottom row.
unordered_set<long long> failedStates;
bool buildInner(int r, pair<int,int> prevEnd);
bool build(int r, pair<int,int> prevEnd) {
	if (r > N) return true;
	if (++bandAttempts > 60000) return false;
	long long stateKey = ((long long)r * (N + 2) + prevEnd.first) * (N + 2) + prevEnd.second + 1;
	if (failedStates.count(stateKey)) return false;
	bool ok = buildInner(r, prevEnd);
	if (!ok) failedStates.insert(stateKey);
	return ok;
}
bool buildInner(int r, pair<int,int> prevEnd) {
	int rem = N - r + 1;
	vector<int> heights;
	if (rem <= 3) heights = {rem};
	else if (rem == 4) heights = {4, 3};
	else if (rem == 5) heights = {5, 3};
	else heights = {3, 6};
	for (int h : heights) {
		int r1 = r + h - 1;
		bool lastBand = (r1 == N);
		vector<pair<int,int>> starts;
		if (prevEnd.first == -1) {
			for (int rr = r; rr <= r1; rr++)
				for (int cc = 1; cc <= rr; cc++)
					if (!trapG[rr][cc]) starts.emplace_back(rr, cc);
			sort(starts.begin(), starts.end(), [&](pair<int,int> A, pair<int,int> B) {
				return bandDeg(r, r1, A.first, A.second) < bandDeg(r, r1, B.first, B.second);
			});
			if ((int)starts.size() > 40) starts.resize(40);
		} else {
			for (int cc : {prevEnd.second, prevEnd.second + 1})
				if (cc >= 1 && cc <= r && !trapG[r][cc]) starts.emplace_back(r, cc);
		}
		pair<int,int> exit = lastBand ? make_pair(-1, -1) : make_pair(-2, -2);
		for (auto s : starts) {
			BandSolver bs;
			bs.r0 = r; bs.r1 = r1; bs.blocked = trapG;
			if (bs.solve(s, exit)) {
				size_t saved = answer.size();
				for (auto &p : bs.path) answer.push_back(p);
				if (build(r1 + 1, bs.path.back())) return true;
				answer.resize(saved);
			}
		}
	}
	return false;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int K;
	if (!(cin >> N >> K)) return 0;
	trapG.assign(N + 2, {});
	for (int i = 1; i <= N + 1; i++) trapG[i].assign(i + 2, 0);
	for (int i = 0; i < K; i++) { int x, y; cin >> x >> y; trapG[x][y] = 1; }
	if (!build(1, {-1, -1})) return 0;
	cout << answer.size() << "\n";
	for (auto &p : answer) cout << p.first << ' ' << p.second << "\n";
	return 0;
}
