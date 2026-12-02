// PL17G Gravitational Tetris
// A move adds one tetromino's column vector; afterwards every
// column drops by the current minimum height (the full rows
// clear). Clearing never changes height DIFFERENCES, so it
// suffices to add pieces until all ten heights are equal -
// then the board clears at once. The only extra care is the
// move order: no proper prefix of the move list may already
// equalise the board.
//
// Construction for a target height T: column i still needs
// r_i = T - H_i blocks. A pieces supply multiples of 4 in one
// column, so the residues rho_i = r_i mod 4 must come from
// the width >= 2 pieces (counts 0..3 per starting column are
// enough modulo 4). A left-to-right DP over Z4 finds those
// counts; the total-sum invariant forces T = S/2 (mod 2)
// where S = sum H_i (S is even for valid states). A fillers
// then make up the rest. Finally the moves are ordered by a
// swap-repair loop (swapping an early-completing move with a
// later, different move) and the whole sequence is verified
// by simulation before printing; if an attempt fails, T is
// raised by 4 and the search repeated with a shuffled order.
#include <bits/stdc++.h>
using namespace std;
struct Piece { char name; vector<int> v; };
static vector<Piece> PIECES; // wide pieces (width >= 2)
static vector<Piece> ALL;    // including A
static int H[10];
static int rho_[10];
static int dpMemo[11][4][4][4];
static vector<pair<int, int>> dpChoice[11][4][4][4]; // (piece idx, count) at column i
static mt19937 rng(20261201);

static bool dfsEnum(int ti, int i, const vector<int> &types, int a1, int a2, int a3, int a4,
					vector<pair<int, int>> &cur, int a, int b, int c);
static bool dfs(int i, int a, int b, int c) {
	if (i == 10) return a == 0 && b == 0 && c == 0;
	int &mem = dpMemo[i][a][b][c];
	if (mem != -1) return mem == 1;
	mem = 0;
	vector<int> types;
	for (int t = 0; t < (int)PIECES.size(); t++) {
		int start = -1;
		// piece t applies at start i if its leftmost column is i: encode via v offset below
		(void)start; (void)t;
	}
	// collect piece types whose width fits when starting at column i
	vector<pair<int, const Piece *>> avail;
	for (auto &p : PIECES) {
		int w = (int)p.v.size();
		if (i + w <= 10) avail.push_back({(int)(&p - &PIECES[0]), &p});
	}
	// order: even first-coefficient types first, odd last (prunes the enumeration)
	sort(avail.begin(), avail.end(), [&](auto &x, auto &y) {
		return (x.second->v[0] % 2) < (y.second->v[0] % 2);
	});
	vector<int> tids;
	for (auto &pr : avail) tids.push_back(pr.first);
	vector<pair<int, int>> cur;
	if (dfsEnum(0, i, tids, 0, 0, 0, 0, cur, a, b, c)) {
		mem = 1;
		dpChoice[i][a][b][c] = cur;
		return true;
	}
	return false;
}
static bool dfsEnum(int ti, int i, const vector<int> &types, int a1, int a2, int a3, int a4,
					vector<pair<int, int>> &cur, int a, int b, int c) {
	if (ti == (int)types.size()) {
		if ( (a + a1) % 4 != rho_[i] ) return false;
		return dfs(i + 1, (b + a2) % 4, (c + a3) % 4, a4 % 4);
	}
	const Piece &p = PIECES[types[ti]];
	int w = (int)p.v.size();
	for (int cnt = 0; cnt <= 3; cnt++) {
		int n1 = a1 + cnt * p.v[0];
		int n2 = a2 + (w > 1 ? cnt * p.v[1] : 0);
		int n3 = a3 + (w > 2 ? cnt * p.v[2] : 0);
		int n4 = a4 + (w > 3 ? cnt * p.v[3] : 0);
		if (cnt) cur.push_back({types[ti], cnt});
		if (dfsEnum(ti + 1, i, types, n1 % 4, n2 % 4, n3 % 4, n4 % 4, cur, a, b, c)) return true;
		if (cnt) cur.pop_back();
	}
	return false;
}

// simulate a move sequence; return -1 if it clears exactly at the end,
// else the index of the first move after which the board is all zero
// (or -2 if it never reaches all zero)
static int simulate(const vector<pair<char, int>> &moves, const vector<Piece> &byName) {
	int h[10];
	for (int i = 0; i < 10; i++) h[i] = H[i];
	for (size_t k = 0; k < moves.size(); k++) {
		const Piece *pc = nullptr;
		for (auto &p : byName) if (p.name == moves[k].first) pc = &p;
		int s = moves[k].second;
		for (size_t j = 0; j < pc->v.size(); j++) h[s + j] += pc->v[j];
		int mn = *min_element(h, h + 10);
		for (int i = 0; i < 10; i++) h[i] -= mn;
		bool zero = true;
		for (int i = 0; i < 10; i++) zero &= h[i] == 0;
		if (zero) return k == moves.size() - 1 ? -1 : (int)k;
	}
	return -2;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	for (int i = 0; i < 10; i++) if (!(cin >> H[i])) return 0;
	ALL = {
		{'A', {4}}, {'B', {1, 1, 1, 1}}, {'C', {2, 2}}, {'D', {1, 2, 1}},
		{'E', {1, 3}}, {'F', {2, 1, 1}}, {'G', {3, 1}}, {'H', {1, 1, 2}},
	};
	PIECES.assign(ALL.begin() + 1, ALL.end());
	int S = 0, mx = 0;
	for (int i = 0; i < 10; i++) { S += H[i]; mx = max(mx, H[i]); }
	int tau0 = (S / 2) % 2;
	for (int attempt = 0; attempt < 60; attempt++) {
		int tau = (attempt % 2 == 0) ? tau0 : (tau0 + 2) % 4;
		int T = mx + 44 + 4 * (attempt / 2);
		while (T % 4 != tau) T++;
		for (int i = 0; i < 10; i++) rho_[i] = ((T - H[i]) % 4 + 4) % 4;
		memset(dpMemo, -1, sizeof(dpMemo));
		shuffle(PIECES.begin(), PIECES.end(), rng);
		if (!dfs(0, 0, 0, 0)) continue;
		// reconstruct wide-piece counts per (piece, start)
		map<pair<int, int>, int> wide; // (piece idx in PIECES, start) -> count
		{
			int a = 0, b = 0, c = 0;
			for (int i = 0; i < 10; i++) {
				auto ch = dpChoice[i][a][b][c];
				int adds[4] = {0, 0, 0, 0};
				for (auto &pr : ch) {
					wide[{pr.first, i}] += pr.second;
					const Piece &p = PIECES[pr.first];
					for (size_t j = 0; j < p.v.size(); j++) adds[j] += pr.second * p.v[j];
				}
				int na = (b + adds[1]) % 4, nb = (c + adds[2]) % 4, nc = adds[3] % 4;
				a = na; b = nb; c = nc;
			}
		}
		// build the move multiset
		vector<pair<char, int>> moves;
		int v[10] = {};
		bool ok = true;
		for (auto &kv : wide) {
			const Piece &p = PIECES[kv.first.first];
			int s = kv.first.second;
			for (size_t j = 0; j < p.v.size(); j++) v[s + j] += kv.second * p.v[j];
			for (int k = 0; k < kv.second; k++) moves.push_back({p.name, s});
		}
		for (int i = 0; i < 10; i++) {
			int rem = (T - H[i]) - v[i];
			if (rem < 0 || rem % 4 != 0) { ok = false; break; }
			for (int k = 0; k < rem / 4; k++) moves.push_back({'A', i});
		}
		if (!ok) continue;
		if ((int)moves.size() > 1000) continue;
		// order the moves: swap-repair any early completion
		for (int rep = 0; rep < 20000; rep++) {
			int bad = simulate(moves, ALL);
			if (bad == -1) {
				cout << moves.size() << "\n";
				for (auto &mv : moves) cout << mv.first << ' ' << mv.second + 1 << "\n";
				return 0;
			}
			if (bad < 0) break; // never completes: abandon this attempt
			int j = -1;
			for (int t = bad + 1; t < (int)moves.size(); t++)
				if (moves[t] != moves[bad]) { j = t; break; }
			if (j < 0) break; // all later moves identical: abandon
			swap(moves[bad], moves[j]);
		}
	}
	return 0;
}
