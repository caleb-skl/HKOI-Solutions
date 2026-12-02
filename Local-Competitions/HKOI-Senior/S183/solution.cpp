// S183 Desktop Icons
// For a fixed wallpaper with wT white tiles and bT black tiles, the best
// visible sum is: sum of the top min(#B icons, wT) black-icon values
// (placed on white tiles) + sum of the top min(#W icons, bT) white-icon
// values (placed on black tiles). Take the best wallpaper.
// If N = R*C no drag is possible; the sum is whatever the initial
// placement gives on the best wallpaper, M = 0.
// Otherwise empty slots exist. Call the chosen icons "selected".
// Movers: a = selected B on a B tile, b = selected W on a W tile,
// c = unselected B on a W tile, d = unselected W on a B tile.
// X = {a, d} need white-tile slots, Y = {b, c} need black-tile slots.
// |X| - |Y| equals the net number of empty slots that must change tile
// colour, so the excess movers on the heavier side can (and must) drag
// directly into empty slots of the colour they need - such a slot
// always exists by the same counting. After that |X| = |Y|, and the
// remaining movers form one alternating cycle x1 y1 x2 y2 ... where
// each icon's target is the next icon's slot (x's sit on black tiles,
// y's on white tiles, so every target colour matches). Rotating the
// cycle through an empty slot takes L + 1 drags. Total drags are at
// most (#movers) + 1 <= N + 1 <= R*C <= 6400, within the limit.
#include <bits/stdc++.h>
using namespace std;

struct Icon {
	int r, c;      // 0-indexed current slot
	int col;       // 0 = B, 1 = W
	long long val;
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, R, C;
	if (!(cin >> N >> R >> C)) return 0;
	vector<Icon> icons(N);
	for (int i = 0; i < N; i++) {
		int r, c, v;
		char d;
		cin >> r >> c >> d >> v;
		icons[i] = {r - 1, c - 1, d == 'W' ? 1 : 0, v};
	}
	int K;
	cin >> K;
	vector<vector<string>> wall(K, vector<string>(R));
	for (int k = 0; k < K; k++)
		for (int i = 0; i < R; i++) cin >> wall[k][i];
	auto tileCol = [&](int k, int r, int c) { return wall[k][r][c] == 'W' ? 1 : 0; };

	long long bestS = -1;
	int bestW = 0;
	vector<char> bestSel(N, 0);

	if (N == R * C) {
		for (int k = 0; k < K; k++) {
			long long s = 0;
			for (auto &ic : icons)
				if (ic.col != tileCol(k, ic.r, ic.c)) s += ic.val;
			if (s > bestS) { bestS = s; bestW = k; }
		}
		cout << bestS << ' ' << bestW + 1 << " 0\n";
		return 0;
	}

	// icon indices by colour, sorted by value desc (ties: prefer icons
	// already on an opposite-colour tile, to reduce movers)
	vector<int> byCol[2];
	for (int i = 0; i < N; i++) byCol[icons[i].col].push_back(i);
	for (int k = 0; k < K; k++) {
		int wT = 0, bT = 0;
		for (int i = 0; i < R; i++)
			for (int j = 0; j < C; j++)
				(tileCol(k, i, j) == 1 ? wT : bT)++;
		vector<char> sel(N, 0);
		long long s = 0;
		for (int col = 0; col < 2; col++) {
			int cap = (col == 0 ? wT : bT); // B icons go on W tiles, W on B
			auto &vec = byCol[col];
			sort(vec.begin(), vec.end(), [&](int a, int b) {
				if (icons[a].val != icons[b].val) return icons[a].val > icons[b].val;
				bool ao = icons[a].col != tileCol(k, icons[a].r, icons[a].c);
				bool bo = icons[b].col != tileCol(k, icons[b].r, icons[b].c);
				return ao > bo;
			});
			int take = min((int)vec.size(), cap);
			for (int t = 0; t < take; t++) {
				sel[vec[t]] = 1;
				s += icons[vec[t]].val;
			}
		}
		if (s > bestS) { bestS = s; bestW = k; bestSel = sel; }
	}

	int k = bestW;
	// slot occupancy and the list of empty slots
	vector<vector<int>> slotIcon(R, vector<int>(C, -1));
	for (int i = 0; i < N; i++) slotIcon[icons[i].r][icons[i].c] = i;
	vector<pair<int,int>> blanks;
	for (int i = 0; i < R; i++)
		for (int j = 0; j < C; j++)
			if (slotIcon[i][j] < 0) blanks.push_back({i, j});
	vector<int> posR(N), posC(N);
	for (int i = 0; i < N; i++) { posR[i] = icons[i].r; posC[i] = icons[i].c; }

	// classify movers
	vector<int> X, Y; // X needs a W-tile slot, Y needs a B-tile slot
	for (int i = 0; i < N; i++) {
		int tc = tileCol(k, icons[i].r, icons[i].c);
		bool sel = bestSel[i];
		if (icons[i].col == 0) {          // black icon
			if (sel && tc == 0) X.push_back(i);       // a
			else if (!sel && tc == 1) Y.push_back(i); // c
		} else {                          // white icon
			if (sel && tc == 1) Y.push_back(i);       // b
			else if (!sel && tc == 0) X.push_back(i); // d
		}
	}
	struct Drag { int r1, c1, r2, c2; };
	vector<Drag> drags;
	auto doDragTo = [&](int icon, int tr, int tc) {
		drags.push_back({posR[icon] + 1, posC[icon] + 1, tr + 1, tc + 1});
		slotIcon[tr][tc] = icon;
		slotIcon[posR[icon]][posC[icon]] = -1;
		// the vacated slot becomes a blank; the target stops being one
		for (auto &b : blanks)
			if (b.first == tr && b.second == tc) { b = {posR[icon], posC[icon]}; break; }
		posR[icon] = tr;
		posC[icon] = tc;
	};
	// Phase 1: excess movers drag directly into a blank of the needed colour
	while (X.size() != Y.size()) {
		bool xSide = X.size() > Y.size();
		int need = xSide ? 1 : 0; // tile colour needed: W = 1 for X, B = 0 for Y
		int br = -1, bc = -1;
		for (auto &b : blanks)
			if (tileCol(k, b.first, b.second) == need) { br = b.first; bc = b.second; break; }
		// br must exist by the counting argument in the header comment
		int icon = xSide ? X.back() : Y.back();
		if (xSide) X.pop_back(); else Y.pop_back();
		doDragTo(icon, br, bc);
	}
	// Phase 2: balanced alternating cycle through one blank
	if (!X.empty()) {
		vector<int> cyc;
		for (size_t i = 0; i < X.size(); i++) {
			cyc.push_back(X[i]);
			cyc.push_back(Y[i]);
		}
		int L = cyc.size();
		int br = blanks[0].first, bc = blanks[0].second;
		auto rotDrag = [&](int icon) {
			int orr = posR[icon], occ = posC[icon];
			doDragTo(icon, br, bc);
			br = orr; bc = occ;
		};
		rotDrag(cyc[0]);
		for (int idx = L - 1; idx >= 1; idx--) rotDrag(cyc[idx]);
		rotDrag(cyc[0]);
	}
	cout << bestS << ' ' << bestW + 1 << ' ' << drags.size() << "\n";
	for (auto &d : drags)
		cout << d.r1 << ' ' << d.c1 << ' ' << d.r2 << ' ' << d.c2 << "\n";
	return 0;
}
