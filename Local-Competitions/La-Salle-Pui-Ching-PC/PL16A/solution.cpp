// PL16A Shuttle Bus
// Hamiltonian path from (1,1) over the free cells of a 2 x N
// board with blocked cells (churches), N up to 1e9 but the
// blocked columns are sparse. Column-scan plug DP: the
// frontier state is the pair of segment labels on the two
// cells of the next column - S (the segment whose other end
// is the start), F (the segment whose other end is the unique
// finished endpoint), X (a detached segment, necessarily with
// both ends on the frontier) - plus flags for "the finished
// endpoint exists" and "the path is complete". A column
// transition enumerates the vertical edge and the two
// outgoing edges, joins the pieces with a union-find, and
// checks the ends accounting of every resulting segment:
// (live ends) + (permanent ends) = 2 - (far ends behind S/F
// plugs). Long runs of empty columns are applied by binary
// exponentiation of the transition function.
#include <bits/stdc++.h>
using namespace std;
const int P0 = 0, PS = 1, PF = 2, PX = 3, PS0 = 4; // plug labels; PS0 = start, no edge yet
struct State {
	int p[2];
	bool fUsed, complete;
	bool operator<(State const &o) const {
		return tie(p[0], p[1], fUsed, complete) < tie(o.p[0], o.p[1], o.fUsed, o.complete);
	}
	bool operator==(State const &o) const {
		return p[0] == o.p[0] && p[1] == o.p[1] && fUsed == o.fUsed && complete == o.complete;
	}
};
struct DSU {
	int par[6];
	void init() { iota(par, par + 6, 0); }
	int find(int x) { return par[x] == x ? x : par[x] = find(par[x]); }
	void unite(int a, int b) { par[find(a)] = find(b); }
};
// All transitions for one column. mask bit r set = cell r blocked.
// in plugs are labels (PS0 only on cell 0 when isFirst).
static vector<State> transColumn(const State &st, int mask, bool isFirst, bool isLast) {
	vector<State> out;
	if (st.complete) {
		if (mask == 3 && st.p[0] == 0 && st.p[1] == 0) out.push_back(st);
		return out;
	}
	for (int r = 0; r < 2; r++)
		if (st.p[r] != 0 && (mask >> r & 1)) return out; // plug into a blocked cell
	bool freeCell[2] = {!(mask & 1), !(mask & 2)};
	for (int v = 0; v <= 1; v++) {
		if (v && !(freeCell[0] && freeCell[1])) continue;
		for (int o0 = 0; o0 <= 1; o0++) for (int o1 = 0; o1 <= 1; o1++) {
			int o[2] = {o0, o1};
			bool bad = false;
			for (int r = 0; r < 2; r++) if (o[r] && (!freeCell[r] || isLast)) bad = true;
			if (bad) continue;
			int deg[2] = {0, 0};
			for (int r = 0; r < 2; r++) {
				int pl = st.p[r];
				deg[r] = (pl == PS || pl == PF || pl == PX) ? 1 : 0;
				if (v) deg[r] += 1;
				deg[r] += o[r];
			}
			for (int r = 0; r < 2; r++) if (freeCell[r]) {
				if (deg[r] == 0 || deg[r] > 2) bad = true;
				if (isFirst && r == 0 && deg[r] > 1) bad = true; // start is an endpoint
			}
			if (bad) continue;
			DSU dsu; dsu.init();
			// elements: 0,1 = in plugs; 2,3 = cells; 4,5 = out plugs
			for (int r = 0; r < 2; r++) if (st.p[r] != 0) dsu.unite(r, 2 + r);
			if (st.p[0] == PX && st.p[1] == PX) dsu.unite(0, 1); // same segment
			if (v) dsu.unite(2, 3);
			for (int r = 0; r < 2; r++) if (o[r]) dsu.unite(2 + r, 4 + r);
			// analyse classes that contain a cell
			struct Cls { bool hasS = false, hasF = false, hasX = false; int live = 0, perm = 0, cells = 0; int outLabel[2] = {0, 0}; };
			map<int, Cls> classes;
			for (int r = 0; r < 2; r++) if (freeCell[r]) {
				Cls &c = classes[dsu.find(2 + r)];
				c.cells++;
				if (deg[r] == 1 && !o[r] && !(isFirst && r == 0)) c.perm++;
			}
			for (int r = 0; r < 2; r++) {
				int pl = st.p[r];
				if (pl == 0) continue;
				Cls &c = classes[dsu.find(r)];
				if (pl == PS || pl == PS0) c.hasS = true;
				if (pl == PF) c.hasF = true;
				if (pl == PX) c.hasX = true;
			}
			for (int r = 0; r < 2; r++) if (o[r]) {
				Cls &c = classes[dsu.find(4 + r)];
				c.live++;
				c.outLabel[r] = 1; // mark which row's out plug (label decided later)
			}
			int newF = 0;
			bool completing = false, ok = true;
			int outLab[2] = {0, 0};
			for (auto &kv : classes) {
				Cls &c = kv.second;
				if (c.cells == 0) continue;
				int far = (c.hasS ? 1 : 0) + (c.hasF ? 1 : 0);
				if (c.live + c.perm != 2 - far) { ok = false; break; }
				if (c.hasF && c.perm >= 1) { ok = false; break; }
				if (c.perm == 2 && !c.hasS) { ok = false; break; }
				if (c.perm == 1 && !c.hasF) newF++;
				if (c.live == 2) {
					for (int r = 0; r < 2; r++) if (c.outLabel[r]) outLab[r] = PX;
				} else if (c.live == 1) {
					int lab = c.hasS ? PS : PF;
					for (int r = 0; r < 2; r++) if (c.outLabel[r]) outLab[r] = lab;
				}
				bool comp = c.hasS && c.live == 0 && (c.perm == 1 || c.hasF);
				if (comp) completing = true;
			}
			if (!ok) continue;
			if (st.fUsed + newF > 1) continue;
			if (completing) {
				// nothing else may be alive: all free cells in this class, no out plugs
				if (outLab[0] || outLab[1]) continue;
				int totalCells = 0;
				for (auto &kv : classes) totalCells += kv.second.cells;
				int compCells = 0;
				for (auto &kv : classes) if (kv.second.hasS) compCells += kv.second.cells;
				if (totalCells != compCells) continue;
				// also no other class may carry an in-plug
				bool otherPlug = false;
				for (auto &kv : classes) if (!kv.second.hasS && kv.second.cells == 0) { /* plug-only class impossible */ }
				for (int r = 0; r < 2; r++) {
					if (st.p[r] != 0 && dsu.find(r) != dsu.find(2)) {
						// in-plug whose class is not the completing one (cell 0 may be blocked;
						// use the completing class root via a cell with hasS)
					}
				}
				(void)otherPlug;
				State ns; ns.p[0] = ns.p[1] = 0; ns.fUsed = true; ns.complete = true;
				out.push_back(ns);
				continue;
			}
			State ns; ns.p[0] = outLab[0]; ns.p[1] = outLab[1];
			ns.fUsed = st.fUsed || newF == 1; ns.complete = false;
			// validate plug combination
			int a = ns.p[0], b = ns.p[1];
			if ((a == PS && b == PS) || (a == PF && b == PF)) continue;
			if ((a == PX) != (b == PX)) continue;
			out.push_back(ns);
		}
	}
	sort(out.begin(), out.end());
	out.erase(unique(out.begin(), out.end()), out.end());
	return out;
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long N, M;
	if (!(cin >> N >> M)) return 0;
	set<pair<int, long long>> churches;
	long long freeCells = 2 * N;
	for (long long i = 0; i < M; i++) {
		int X; long long Y;
		cin >> X >> Y;
		if (churches.insert({X, Y}).second) freeCells--;
	}
	if (freeCells == 1) { cout << "Yes\n"; return 0; }
	map<long long, int> colMask;
	for (auto &ch : churches) colMask[ch.second] |= (ch.first == 1 ? 1 : 2);
	// state set after processing some columns
	set<State> cur, nxt;
	State init; init.p[0] = PS0; init.p[1] = 0; init.fUsed = false; init.complete = false;
	// column 1
	{
		int mask = colMask.count(1) ? colMask[1] : 0;
		for (auto &t : transColumn(init, mask, true, N == 1)) cur.insert(t);
	}
	if (N == 1) {
		bool yes = false;
		for (auto &s : cur) yes |= s.complete;
		cout << (yes ? "Yes" : "No") << "\n";
		return 0;
	}
	// precompute FULL-column transition (not last) as a function over indexed states
	vector<State> allStates;
	{
		int combos[8][2] = {{0,0},{PS,0},{0,PS},{PF,0},{0,PF},{PS,PF},{PF,PS},{PX,PX}};
		for (auto &cb : combos) for (int f = 0; f <= 1; f++) for (int cp = 0; cp <= 1; cp++) {
			if (cp && (cb[0] || cb[1])) continue;
			State s; s.p[0] = cb[0]; s.p[1] = cb[1]; s.fUsed = f; s.complete = cp;
			allStates.push_back(s);
		}
	}
	map<State, int> idx;
	for (int i = 0; i < (int)allStates.size(); i++) idx[allStates[i]] = i;
	int SZ = allStates.size();
	vector<vector<int>> fullTrans(SZ);
	for (int i = 0; i < SZ; i++)
		for (auto &t : transColumn(allStates[i], 0, false, false)) fullTrans[i].push_back(idx[t]);
	// function powers: pw[k][i] = bitmask of states reachable after 2^k full columns
	vector<vector<vector<unsigned long long>>> pw;
	pw.push_back({});
	for (int i = 0; i < SZ; i++) {
		vector<unsigned long long> bits((SZ + 63) / 64, 0);
		for (int t : fullTrans[i]) bits[t / 64] |= 1ULL << (t % 64);
		pw[0].push_back(bits);
	}
	for (int k = 1; (1LL << k) <= N; k++) {
		vector<vector<unsigned long long>> curPw;
		for (int i = 0; i < SZ; i++) {
			vector<unsigned long long> bits((SZ + 63) / 64, 0);
			for (int mid = 0; mid < SZ; mid++) if (pw[k - 1][i][mid / 64] >> (mid % 64) & 1ULL) {
				for (int w = 0; w < (SZ + 63) / 64; w++) bits[w] |= pw[k - 1][mid][w];
			}
			curPw.push_back(bits);
		}
		pw.push_back(curPw);
	}
	auto applyFull = [&](set<State> states, long long len) {
		set<State> res;
		vector<unsigned long long> acc((SZ + 63) / 64, 0);
		for (auto &s : states) {
			int i = idx[s];
			long long l = len;
			vector<unsigned long long> bits((SZ + 63) / 64, 0);
			bits[i / 64] |= 1ULL << (i % 64);
			int k = 0;
			while (l) {
				if (l & 1LL) {
					vector<unsigned long long> nb((SZ + 63) / 64, 0);
					for (int mid = 0; mid < SZ; mid++) if (bits[mid / 64] >> (mid % 64) & 1ULL)
						for (int w = 0; w < (SZ + 63) / 64; w++) nb[w] |= pw[k][mid][w];
					bits = nb;
				}
				l >>= 1; k++;
			}
			for (int w = 0; w < (SZ + 63) / 64; w++) acc[w] |= bits[w];
		}
		for (int i = 0; i < SZ; i++) if (acc[i / 64] >> (i % 64) & 1ULL) res.insert(allStates[i]);
		return res;
	};
	long long pos = 2;
	auto specials = colMask; // columns with churches
	while (pos <= N && !cur.empty()) {
		long long nextSpecial = N + 1;
		auto it = specials.lower_bound(pos);
		if (it != specials.end()) nextSpecial = it->first;
		if (nextSpecial > pos) {
			long long runEnd = min(nextSpecial - 1, N);
			if (runEnd == N) {
				// full columns pos..N-1 by exponentiation, then column N as last
				if (N - 1 >= pos) cur = applyFull(cur, N - pos);
				nxt.clear();
				for (auto &s : cur) for (auto &t : transColumn(s, 0, false, true)) nxt.insert(t);
				cur = nxt;
				pos = N + 1;
			} else {
				cur = applyFull(cur, runEnd - pos + 1);
				pos = runEnd + 1;
			}
		} else {
			int mask = specials[pos];
			nxt.clear();
			for (auto &s : cur) for (auto &t : transColumn(s, mask, false, pos == N)) nxt.insert(t);
			cur = nxt;
			pos++;
		}
	}
	bool yes = false;
	for (auto &s : cur) yes |= s.complete;
	cout << (yes ? "Yes" : "No") << "\n";
	return 0;
}
