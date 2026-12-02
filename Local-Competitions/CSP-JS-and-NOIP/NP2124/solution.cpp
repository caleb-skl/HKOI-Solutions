// NP2124 - Chessboard
// Pieces are placed one by one (never removed). After each
// placement, count the distinct destinations of the new piece:
// state-1 edges reach neighbours; state-2 edges reach along
// straight runs up to the nearest piece; state-3 edges reach
// the whole connected component of empty cells (in the
// state-3 graph) plus adjacent capturable enemy pieces.
// State-1 and state-2 parts are computed in a forward pass
// (ordered sets of occupied cells per state-2 run). State-3
// parts are computed in a reverse pass: un-placing pieces
// only adds empty cells, so DSU maintains the components;
// each component keeps the set of its occupied boundary
// cells (for capture counts) in a log-structured sorted
// store, and the list of its cells by row/column (to count
// how many state-2 ray cells already lie in the component).
#include <bits/stdc++.h>
using namespace std;

// ---------- log-structured boundary store ----------
// Keys pack (col, lv, id): sorted by col, then lv, then id.
using Key = long long;
static inline Key makeKey(int lv, int col, int id) {
	return ((Key)col << 36) | ((Key)lv << 19) | (Key)id;
}
static inline int keyId(Key k) { return (int)(k & 0x7FFFF); }

struct BndLevel {
	vector<Key> keys; // sorted, unique by id
	vector<int> bit;  // Fenwick over alive flags (1 = alive)
	void rebuild() {
		bit.assign(keys.size() + 1, 0);
		for (size_t i = 0; i < keys.size(); i++) bit[i + 1] = 1;
		for (size_t i = 1; i < bit.size(); i++) {
			size_t j = i + (i & (~i + 1));
			if (j < bit.size()) bit[j] += bit[i];
		}
	}
	void bitAdd(int idx, int delta) {
		for (int i = idx + 1; i < (int)bit.size(); i += i & (-i)) bit[i] += delta;
	}
	int bitSum(int idx) const { // sum over [0..idx]
		int s = 0;
		for (int i = idx + 1; i > 0; i -= i & (-i)) s += bit[i];
		return s;
	}
	// number of alive entries with key <= k
	int countLE(Key k) const {
		int idx = (int)(upper_bound(keys.begin(), keys.end(), k) - keys.begin()) - 1;
		if (idx < 0) return 0;
		return bitSum(idx);
	}
	bool contains(Key k) const {
		auto it = lower_bound(keys.begin(), keys.end(), k);
		if (it == keys.end() || *it != k) return false;
		int idx = (int)(it - keys.begin());
		return bitSum(idx) - (idx ? bitSum(idx - 1) : 0) > 0;
	}
};

struct Bnd {
	vector<BndLevel> lv; // level i capacity ~ 24 << i
	static size_t cap(int i) { return (size_t)24 << i; }
	void ensureLevel(int i) { if ((int)lv.size() <= i) lv.resize(i + 1); }
	// merge sorted unique alive keys `items` into level i (dropping dead)
	void addToLevel(int i, vector<Key>& items) {
		if (items.empty()) return;
		ensureLevel(i);
		BndLevel& L = lv[i];
		// collect alive keys of L
		vector<Key> cur;
		cur.reserve(L.keys.size());
		for (size_t t = 0; t < L.keys.size(); t++) {
			int alive = L.bitSum((int)t) - (t ? L.bitSum((int)t - 1) : 0);
			if (alive) cur.push_back(L.keys[t]);
		}
		vector<Key> merged;
		merged.reserve(cur.size() + items.size());
		merge(cur.begin(), cur.end(), items.begin(), items.end(), back_inserter(merged));
		merged.erase(unique(merged.begin(), merged.end(),
			[](Key a, Key b) { return keyId(a) == keyId(b); }), merged.end());
		if (merged.size() > cap(i)) {
			L.keys.clear(); L.bit.clear();
			addToLevel(i + 1, merged);
		} else {
			L.keys = move(merged);
			L.rebuild();
		}
	}
	void insert(Key k) {
		if (contains(k)) return;
		vector<Key> one{k};
		addToLevel(0, one);
	}
	bool contains(Key k) const {
		for (const auto& L : lv) if (L.contains(k)) return true;
		return false;
	}
	void erase(Key k) {
		for (auto& L : lv) {
			auto it = lower_bound(L.keys.begin(), L.keys.end(), k);
			if (it != L.keys.end() && *it == k) {
				int idx = (int)(it - L.keys.begin());
				int alive = L.bitSum(idx) - (idx ? L.bitSum(idx - 1) : 0);
				if (alive) L.bitAdd(idx, -1);
				return;
			}
		}
	}
	// alive entries with the given col and lv <= lvMax
	int count(int col, int lvMax) const {
		Key hi = makeKey(lvMax, col, 0x7FFFF);
		Key below = makeKey(0x1FFFF, col - 1, 0x7FFFF); // all entries with smaller col
		int total = 0;
		for (const auto& L : lv) total += L.countLE(hi) - (col > 0 ? L.countLE(below) : 0);
		return total;
	}
	void mergeFrom(Bnd& other) {
		for (size_t i = 0; i < other.lv.size(); i++) {
			BndLevel& L = other.lv[i];
			if (L.keys.empty()) continue;
			vector<Key> alive;
			alive.reserve(L.keys.size());
			for (size_t t = 0; t < L.keys.size(); t++) {
				int a = L.bitSum((int)t) - (t ? L.bitSum((int)t - 1) : 0);
				if (a) alive.push_back(L.keys[t]);
			}
			addToLevel((int)i, alive);
		}
		other.lv.clear();
	}
};

// ---------- per-component cell lists (for segment counting) ----------
struct CellLists {
	vector<int> small; // used while size <= 80
	unordered_map<int, vector<int>>* byRow = nullptr;
	unordered_map<int, vector<int>>* byCol = nullptr;
	int m = 1;         // board width (for id -> row/col)
	bool large() const { return byRow != nullptr; }
	void addAll(const vector<int>& cells) {
		if (!large()) {
			small.insert(small.end(), cells.begin(), cells.end());
			if (small.size() > 80) promote();
			return;
		}
		// group by row / col then merge sorted vectors
		unordered_map<int, vector<int>> addR, addC;
		for (int id : cells) {
			addR[id / m].push_back(id % m);
			addC[id % m].push_back(id / m);
		}
		for (auto& [r, vec] : addR) {
			sort(vec.begin(), vec.end());
			auto& dst = (*byRow)[r];
			vector<int> merged;
			merged.reserve(dst.size() + vec.size());
			merge(dst.begin(), dst.end(), vec.begin(), vec.end(), back_inserter(merged));
			dst = move(merged);
		}
		for (auto& [c, vec] : addC) {
			sort(vec.begin(), vec.end());
			auto& dst = (*byCol)[c];
			vector<int> merged;
			merged.reserve(dst.size() + vec.size());
			merge(dst.begin(), dst.end(), vec.begin(), vec.end(), back_inserter(merged));
			dst = move(merged);
		}
	}
	void promote() {
		byRow = new unordered_map<int, vector<int>>();
		byCol = new unordered_map<int, vector<int>>();
		for (int id : small) {
			(*byRow)[id / m].push_back(id % m);
			(*byCol)[id % m].push_back(id / m);
		}
		for (auto& [r, vec] : *byRow) sort(vec.begin(), vec.end());
		for (auto& [c, vec] : *byCol) sort(vec.begin(), vec.end());
		small.clear();
		small.shrink_to_fit();
	}
	void mergeFrom(CellLists& other) {
		if (!other.large()) { addAll(other.small); return; }
		if (!large()) {
			// adopt other's maps, then add our small cells
			byRow = other.byRow; byCol = other.byCol;
			other.byRow = other.byCol = nullptr;
			vector<int> mine = move(small);
			small.clear();
			addAll(mine);
			return;
		}
		// both large: merge other's maps row by row
		for (auto& [r, vec] : *other.byRow) {
			auto& dst = (*byRow)[r];
			vector<int> merged;
			merged.reserve(dst.size() + vec.size());
			merge(dst.begin(), dst.end(), vec.begin(), vec.end(), back_inserter(merged));
			dst = move(merged);
		}
		for (auto& [c, vec] : *other.byCol) {
			auto& dst = (*byCol)[c];
			vector<int> merged;
			merged.reserve(dst.size() + vec.size());
			merge(dst.begin(), dst.end(), vec.begin(), vec.end(), back_inserter(merged));
			dst = move(merged);
		}
		delete other.byRow; delete other.byCol;
		other.byRow = other.byCol = nullptr;
	}
	// count cells with row == line and lo <= col <= hi (horiz),
	// or col == line and lo <= row <= hi (vert)
	int countSeg(bool horiz, int line, int lo, int hi) const {
		if (!large()) {
			int cnt = 0;
			for (int id : small) {
				int r = id / m, c = id % m;
				if (horiz ? (r == line && c >= lo && c <= hi)
				          : (c == line && r >= lo && r <= hi)) cnt++;
			}
			return cnt;
		}
		const auto* mp = horiz ? byRow : byCol;
		auto it = mp->find(line);
		if (it == mp->end()) return 0;
		const vector<int>& v = it->second;
		return (int)(upper_bound(v.begin(), v.end(), hi) - lower_bound(v.begin(), v.end(), lo));
	}
};

// ---------- per-query data from the forward pass ----------
struct Seg { bool horiz; int line, lo, hi; };
struct QInfo {
	vector<Seg> segs;
	int s2cap[4]; int s2capCnt = 0;   // state-2 capture candidates
	int s1cell[4]; int s1cap[4]; int s1cnt = 0; // state-1 destinations (cap: 0 empty, 1 capture)
};

struct Solver {
	int n, m, q, N;
	vector<string> H, V; // H[x]: length m-1; V[x]: length m (x < n-1)
	vector<int> occ;     // cell -> placement index (1..q), 0 = never
	vector<int> pCol, pLv, pCell;
	vector<QInfo> infos;
	vector<long long> ans;

	int id(int x, int y) const { return x * m + y; }
	// edge state between cell u and its neighbour in direction dir
	// dir: 0 = up, 1 = down, 2 = left, 3 = right; -1 if none
	int edgeState(int x, int y, int dir) const {
		if (dir == 0) return x > 0 ? V[x - 1][y] - '0' : -1;
		if (dir == 1) return x < n - 1 ? V[x][y] - '0' : -1;
		if (dir == 2) return y > 0 ? H[x][y - 1] - '0' : -1;
		return y < m - 1 ? H[x][y] - '0' : -1;
	}
	static void nb(int x, int y, int dir, int& nx, int& ny) {
		nx = x + (dir == 1) - (dir == 0);
		ny = y + (dir == 3) - (dir == 2);
	}

	// state-2 runs
	vector<int> runH, posH, runV, posV;
	vector< set<int> > occH, occV; // per run: occupied positions

	void buildRuns() {
		runH.assign(N, 0); posH.assign(N, 0);
		runV.assign(N, 0); posV.assign(N, 0);
		int rh = 0;
		for (int x = 0; x < n; x++) {
			int start = 0;
			for (int y = 0; y < m; y++) {
				if (y > 0 && H[x][y - 1] != '2') { rh++; start = y; }
				runH[id(x, y)] = rh;
				posH[id(x, y)] = y - start;
			}
			rh++;
		}
		occH.assign(rh, {});
		int rv = 0;
		for (int y = 0; y < m; y++) {
			int start = 0;
			for (int x = 0; x < n; x++) {
				if (x > 0 && V[x - 1][y] != '2') { rv++; start = x; }
				runV[id(x, y)] = rv;
				posV[id(x, y)] = x - start;
			}
			rv++;
		}
		occV.assign(rv, {});
	}

	void forwardPass() {
		infos.assign(q + 1, {});
		for (int t = 1; t <= q; t++) {
			int v = pCell[t], x = v / m, y = v % m;
			int col = pCol[t], lv = pLv[t];
			QInfo& qi = infos[t];
			// state-1 neighbours
			for (int dir = 0; dir < 4; dir++) {
				if (edgeState(x, y, dir) != 1) continue;
				int nx, ny; nb(x, y, dir, nx, ny);
				int w = id(nx, ny);
				if (occ[w] == 0) {
					qi.s1cell[qi.s1cnt] = w; qi.s1cap[qi.s1cnt] = 0; qi.s1cnt++;
				} else if (pCol[occ[w]] != col && pLv[occ[w]] <= lv) {
					qi.s1cell[qi.s1cnt] = w; qi.s1cap[qi.s1cnt] = 1; qi.s1cnt++;
				}
			}
			// state-2 rays: horizontal run
			{
				int r = runH[v], p = posH[v];
				const set<int>& S = occH[r];
				auto it = S.upper_bound(p);
				// right
				if (edgeState(x, y, 3) == 2) {
					int runEndY = y + (runLenH(r) - 1 - p);
					if (it != S.end()) {
						int by = y + (*it - p);
						if (by - 1 >= y + 1) qi.segs.push_back({true, x, y + 1, by - 1});
						int bw = id(x, by);
						if (pCol[occ[bw]] != col && pLv[occ[bw]] <= lv)
							qi.s2cap[qi.s2capCnt++] = bw;
					} else if (runEndY >= y + 1) {
						qi.segs.push_back({true, x, y + 1, runEndY});
					}
				}
				// left
				if (edgeState(x, y, 2) == 2) {
					int runStartY = y - p;
					auto it2 = S.lower_bound(p);
					if (it2 != S.begin()) {
						--it2;
						int by = y - (p - *it2);
						if (by + 1 <= y - 1) qi.segs.push_back({true, x, by + 1, y - 1});
						int bw = id(x, by);
						if (pCol[occ[bw]] != col && pLv[occ[bw]] <= lv)
							qi.s2cap[qi.s2capCnt++] = bw;
					} else if (runStartY <= y - 1) {
						qi.segs.push_back({true, x, runStartY, y - 1});
					}
				}
			}
			{
				int r = runV[v], p = posV[v];
				const set<int>& S = occV[r];
				auto it = S.upper_bound(p);
				if (edgeState(x, y, 1) == 2) { // down
					int runEndX = x + (runLenV(r) - 1 - p);
					if (it != S.end()) {
						int bx = x + (*it - p);
						if (bx - 1 >= x + 1) qi.segs.push_back({false, y, x + 1, bx - 1});
						int bw = id(bx, y);
						if (pCol[occ[bw]] != col && pLv[occ[bw]] <= lv)
							qi.s2cap[qi.s2capCnt++] = bw;
					} else if (runEndX >= x + 1) {
						qi.segs.push_back({false, y, x + 1, runEndX});
					}
				}
				if (edgeState(x, y, 0) == 2) { // up
					int runStartX = x - p;
					auto it2 = S.lower_bound(p);
					if (it2 != S.begin()) {
						--it2;
						int bx = x - (p - *it2);
						if (bx + 1 <= x - 1) qi.segs.push_back({false, y, bx + 1, x - 1});
						int bw = id(bx, y);
						if (pCol[occ[bw]] != col && pLv[occ[bw]] <= lv)
							qi.s2cap[qi.s2capCnt++] = bw;
					} else if (runStartX <= x - 1) {
						qi.segs.push_back({false, y, runStartX, x - 1});
					}
				}
			}
			// place the piece
			occ[v] = t;
			occH[runH[v]].insert(posH[v]);
			occV[runV[v]].insert(posV[v]);
		}
	}
	vector<int> lenH, lenV;
	int runLenH(int r) const { return lenH[r]; }
	int runLenV(int r) const { return lenV[r]; }
	void computeRunLens() {
		lenH.assign(occH.size(), 0);
		lenV.assign(occV.size(), 0);
		for (int c = 0; c < N; c++) {
			lenH[runH[c]] = max(lenH[runH[c]], posH[c] + 1);
			lenV[runV[c]] = max(lenV[runV[c]], posV[c] + 1);
		}
	}

	// ---------- reverse pass ----------
	vector<int> parent_, sz_;
	vector<Bnd> bnds;
	vector<CellLists> cells;
	vector<char> active;
	int curT = 0; // placements with index < curT are still occupied

	int find(int u) {
		int r = u;
		while (parent_[r] != r) r = parent_[r];
		while (parent_[u] != r) { int nxt = parent_[u]; parent_[u] = r; u = nxt; }
		return r;
	}
	void unite(int a, int b) {
		a = find(a); b = find(b);
		if (a == b) return;
		if (sz_[a] < sz_[b]) swap(a, b); // a survives
		parent_[b] = a;
		sz_[a] += sz_[b];
		bnds[a].mergeFrom(bnds[b]);
		cells[a].mergeFrom(cells[b]);
	}
	void activate(int u) {
		active[u] = 1;
		parent_[u] = u;
		sz_[u] = 1;
		cells[u].m = m;
		cells[u].addAll({u});
		int x = u / m, y = u % m;
		int nbs[4]; int nnb = 0;
		for (int dir = 0; dir < 4; dir++) {
			if (edgeState(x, y, dir) != 3) continue;
			int nx, ny; nb(x, y, dir, nx, ny);
			nbs[nnb++] = id(nx, ny);
		}
		for (int i = 0; i < nnb; i++) if (active[nbs[i]]) unite(u, nbs[i]);
		int r = find(u);
		// u is no longer occupied: remove it from the boundary
		bnds[r].erase(makeKey(pLv[occ[u]], pCol[occ[u]], u));
		// occupied state-3 neighbours join the boundary
		for (int i = 0; i < nnb; i++) {
			int w = nbs[i];
			if (occ[w] != 0 && occ[w] < curT)
				bnds[r].insert(makeKey(pLv[occ[w]], pCol[occ[w]], w));
		}
	}
	bool state3AdjacentTo(int u, int root) {
		int x = u / m, y = u % m;
		for (int dir = 0; dir < 4; dir++) {
			if (edgeState(x, y, dir) != 3) continue;
			int nx, ny; nb(x, y, dir, nx, ny);
			int w = id(nx, ny);
			if (active[w] && find(w) == root) return true;
		}
		return false;
	}
	void reversePass() {
		parent_.assign(N, -1);
		sz_.assign(N, 0);
		bnds.assign(N, {});
		cells.assign(N, {});
		active.assign(N, 0);
		ans.assign(q + 1, 0);
		curT = q + 1;
		for (int c = 0; c < N; c++) if (occ[c] == 0) activate(c);
		for (int t = q; t >= 1; t--) {
			curT = t;
			int v = pCell[t];
			activate(v);
			int root = find(v);
			long long total = (long long)sz_[root] - 1; // empty state-3 destinations
			total += bnds[root].count(1 - pCol[t], pLv[t]); // state-3 captures
			QInfo& qi = infos[t];
			for (const Seg& s : qi.segs) {
				int segLen = s.hi - s.lo + 1;
				int inside = cells[root].countSeg(s.horiz, s.line, s.lo, s.hi);
				total += segLen - inside;
			}
			for (int i = 0; i < qi.s2capCnt; i++) {
				if (!state3AdjacentTo(qi.s2cap[i], root)) total += 1;
			}
			for (int i = 0; i < qi.s1cnt; i++) {
				int w = qi.s1cell[i];
				if (qi.s1cap[i] == 0) {
					if (!(active[w] && find(w) == root)) total += 1;
				} else {
					if (!state3AdjacentTo(w, root)) total += 1;
				}
			}
			ans[t] = total;
		}
	}

	void run() {
		N = n * m;
		occ.assign(N, 0);
		buildRuns();
		computeRunLens();
		forwardPass();
		// occ[] now holds final placement indices; reverse pass needs
		// pCol/pLv indexed by placement and occ as initial state.
		reversePass();
	}
};

int main() {
	if (!freopen("chess.in", "r", stdin)) return 0;
	if (!freopen("chess.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int T;
	if (!(cin >> T)) return 0;
	while (T--) {
		Solver S;
		int q;
		cin >> S.n >> S.m >> q;
		S.q = q;
		S.H.assign(S.n, "");
		for (int i = 0; i < S.n; i++) cin >> S.H[i];
		S.V.assign(max(0, S.n - 1), "");
		for (int i = 0; i < S.n - 1; i++) cin >> S.V[i];
		S.pCol.assign(q + 1, 0);
		S.pLv.assign(q + 1, 0);
		S.pCell.assign(q + 1, 0);
		for (int t = 1; t <= q; t++) {
			int col, lv, x, y;
			cin >> col >> lv >> x >> y;
			--x; --y;
			S.pCol[t] = col;
			S.pLv[t] = lv;
			S.pCell[t] = S.id(x, y);
		}
		S.run();
		for (int t = 1; t <= q; t++) cout << S.ans[t] << '\n';
	}
	return 0;
}
