// PL16G Monorail
// Place all N straight and M curved tiles as one loop.
// Feasibility: an orthogonal simple polygon has an even
// number of turns, at least 4, and an all-curve cycle is
// only the 2x2 block; so (N, M) is feasible iff N and M are
// both even, M >= 4, and N >= 2 when M >= 6.
// Construction: start from a rectangle (M = 4) or an
// L-shaped hexagon (M = 6) with N + 2t straights, then apply
// t "dent" moves (t = (M - 4)/4 or (M - 6)/4). A dent takes
// a whole straight run s_1..s_R (R >= 2) of the cycle and
// reroutes it one step towards the interior:
//   s_1..s_R  ->  s_1, D, E_1..E_{R-2}, F, s_R
// where D, E_i, F are the interior neighbours of s_1, the
// middle cells and s_R. This converts s_1, s_R to curves and
// adds two new curves (D, F): (dN, dM) = (-2, +4), and it
// creates a new straight run of length R - 2 one step
// deeper, so dents cascade. Always dent a longest run.
#include <bits/stdc++.h>
using namespace std;
using Cell = pair<int, int>; // (row, col)

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	if ((N % 2) || (M % 2) || M < 4 || (M >= 6 && N == 0)) {
		cout << "Impossible\n";
		return 0;
	}
	int t; // number of dents
	vector<Cell> cyc; // the cycle, in order
	vector<vector<Cell>> bases;
	if (M % 4 == 0) {
		t = (M - 4) / 4;
		int P0 = N + 2 * t + 4; // base rectangle perimeter (cells)
		int S = P0 / 2 + 2;     // w + h
		// w even (so the top/bottom runs have even length and the
		// dent capacity sum floor(len/2) reaches t), h = S - w >= 2
		int w = S / 2;
		if (w % 2) w--;
		if (w < 4) w = 4;
		if (S - w < 2) w = S - 2;
		if (w % 2) w--;
		int h = S - w;
		for (int c = 0; c < w; c++) cyc.push_back({0, c});
		for (int r = 1; r < h; r++) cyc.push_back({r, w - 1});
		for (int c = w - 2; c >= 0; c--) cyc.push_back({h - 1, c});
		for (int r = h - 2; r >= 1; r--) cyc.push_back({r, 0});
		bases.push_back(cyc);
	} else {
		t = (M - 6) / 4;
		int P0 = N + 2 * t + 6; // base L perimeter
		int a = P0 / 4 + 1;     // top run parameter
		int b = (P0 - 2 * a) / 2;
		if (b < 2) { b = 2; a = (P0 - 2 * b) / 2; }
		auto buildL = [&](int a, int b) {
			vector<Cell> c;
			for (int cc = 0; cc <= a; cc++) c.push_back({0, cc});
			c.push_back({1, a});
			for (int cc = a - 1; cc >= 1; cc--) c.push_back({1, cc});
			for (int r = 2; r <= b; r++) c.push_back({r, 1});
			c.push_back({b, 0});
			for (int r = b - 1; r >= 1; r--) c.push_back({r, 0});
			return c;
		};
		cyc = buildL(a, b);
		bases.push_back(cyc);
		// alternative (a, b) splits of the same perimeter, plus transposes
		for (int a2 = 2; 2 * a2 + 4 <= P0; a2++) {
			int b2 = (P0 - 2 * a2) / 2;
			if (b2 < 2 || 2 * a2 + 2 * b2 != P0) continue;
			if (a2 == a && b2 == b) continue;
			bases.push_back(buildL(a2, b2));
			vector<Cell> tr;
			for (auto& cell : buildL(a2, b2)) tr.push_back({cell.second, cell.first});
			bases.push_back(tr);
		}
	}
	set<Cell> used;
	auto isStraight = [&](int i) {
		int L = (int)cyc.size();
		Cell prev = cyc[(i + L - 1) % L], cur = cyc[i], nxt = cyc[(i + 1) % L];
		// straight iff prev, cur, nxt are collinear
		return (prev.first - cur.first) == (cur.first - nxt.first) &&
		       (prev.second - cur.second) == (cur.second - nxt.second);
	};
	bool built = false;
	for (auto& base : bases) {
		cyc = base;
		used = set<Cell>(cyc.begin(), cyc.end());
		bool okAll = true;
	for (int d = 0; d < t; d++) {
		int L = (int)cyc.size();
		// collect all maximal straight runs, longest first
		struct Run { int start, len; };
		vector<Run> runs;
		for (int i = 0; i < L; i++) {
			if (isStraight(i) && !isStraight((i + L - 1) % L)) {
				int len = 0;
				while (len < L && isStraight((i + len) % L)) len++;
				if (len >= 2) runs.push_back({i, len});
			}
		}
		sort(runs.begin(), runs.end(), [](const Run& a, const Run& b) { return a.len > b.len; });
		// interior side from the signed area
		long long area2 = 0;
		for (int i = 0; i < L; i++) {
			Cell p = cyc[i], q = cyc[(i + 1) % L];
			area2 += (long long)p.second * q.first - (long long)q.second * p.first;
		}
		bool done = false;
		for (auto rn : runs) {
		  for (int subLen = rn.len; subLen >= 2 && !done; subLen--) {
		   for (int subOff = 0; subOff + subLen <= rn.len && !done; subOff++) {
			int R = subLen;
			vector<Cell> seg;
			for (int j = 0; j < R; j++) seg.push_back(cyc[(rn.start + subOff + j) % L]);
			int dr = seg[1].first - seg[0].first;
			int dc = seg[1].second - seg[0].second;
			int ir, ic;
			if (area2 > 0) { ir = dc; ic = -dr; }
			else { ir = -dc; ic = dr; }
			for (int sgn : {1, -1}) {
				vector<Cell> repl;
				repl.push_back(seg[0]);
				for (int j = 0; j < R; j++)
					repl.push_back({seg[j].first + sgn * ir, seg[j].second + sgn * ic});
				repl.push_back(seg[R - 1]);
				bool ok = true;
				for (size_t j = 1; j + 1 < repl.size(); j++)
					if (used.count(repl[j])) { ok = false; break; }
				if (!ok) continue;
				vector<Cell> ncyc;
				for (int i = 0; i < L - R; i++) ncyc.push_back(cyc[(rn.start + subOff + R + i) % L]);
				vector<Cell> finalCyc = repl;
				finalCyc.insert(finalCyc.end(), ncyc.begin(), ncyc.end());
				cyc = finalCyc;
				used = set<Cell>(cyc.begin(), cyc.end());
				done = true;
				break;
			}
			if (done) break;
		   }
		  }
		}
		if (!done) { okAll = false; break; }
	}
		if (okAll) { built = true; break; }
	}
	if (!built) { cout << "Impossible\n"; return 0; } // unreachable for feasible inputs
	// render (normalise coordinates first)
	int minR = INT_MAX, minC = INT_MAX;
	for (auto& c : cyc) { minR = min(minR, c.first); minC = min(minC, c.second); }
	for (auto& c : cyc) { c.first -= minR; c.second -= minC; }
	int H = 0, W = 0;
	for (auto& c : cyc) { H = max(H, c.first + 1); W = max(W, c.second + 1); }
	vector<string> g(H, string(W, '.'));
	int L = (int)cyc.size();
	map<Cell, int> pos;
	for (int i = 0; i < L; i++) pos[cyc[i]] = i;
	for (int i = 0; i < L; i++) {
		Cell prev = cyc[(i + L - 1) % L], cur = cyc[i], nxt = cyc[(i + 1) % L];
		bool hasN = prev.first == cur.first - 1 || nxt.first == cur.first - 1;
		bool hasS = prev.first == cur.first + 1 || nxt.first == cur.first + 1;
		bool hasW = prev.second == cur.second - 1 || nxt.second == cur.second - 1;
		bool hasE = prev.second == cur.second + 1 || nxt.second == cur.second + 1;
		char ch = '?';
		if (hasW && hasE) ch = '-';
		else if (hasN && hasS) ch = '|';
		else if (hasE && hasS) ch = 'r';
		else if (hasW && hasS) ch = '7';
		else if (hasN && hasE) ch = 'L';
		else if (hasN && hasW) ch = 'J';
		g[cur.first][cur.second] = ch;
	}
	cout << H << ' ' << W << "\n";
	for (auto& row : g) cout << row << "\n";
	return 0;
}
