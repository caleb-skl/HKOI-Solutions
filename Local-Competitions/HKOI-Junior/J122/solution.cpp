// J122 Hotel: tile the R x C hall minus the pillar cell with
// 1 x 2 dominoes, then letter the dominoes so edge-adjacent
// dominoes differ. Tiling is possible iff R * C is odd and the
// pillar is on the majority colour ((r + c) even). Construction
// for R, C >= 3: rows outside a 3-row band around the pillar are
// paired with vertical dominoes; the band's flanks are filled
// with 3 x 2 blocks of horizontal dominoes; a 3 x 3 window around
// the pillar (the pillar lies on its majority colour, so it
// tiles) is finished by backtracking. One-row / one-column halls
// are tiled directly. Letters are greedy: a domino has at most
// 6 neighbours and 26 letters are available.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int R, C, r, c;
	if (!(cin >> R >> C)) return 0;
	cin >> r >> c;
	r--; c--;
	if ((R * C) % 2 == 0 || ((r + c) % 2) != 0) {
		cout << "Impossible\n";
		return 0;
	}
	vector<vector<int>> dom(R, vector<int>(C, -1));
	dom[r][c] = -2; // pillar
	int nextId = 0;
	auto placeV = [&](int x, int y) { // vertical domino (x, y)-(x + 1, y)
		dom[x][y] = dom[x + 1][y] = nextId++;
	};
	auto placeH = [&](int x, int y) { // horizontal domino (x, y)-(x, y + 1)
		dom[x][y] = dom[x][y + 1] = nextId++;
	};
	if (R == 1) {
		// the pillar splits the row into even-length segments
		for (int y = 0; y < c; y += 2) placeH(0, y);
		for (int y = c + 1; y + 1 < C; y += 2) placeH(0, y);
	} else if (C == 1) {
		for (int x = 0; x < r; x += 2) placeV(x, 0);
		for (int x = r + 1; x + 1 < R; x += 2) placeV(x, 0);
	} else {
		int rs; // band top row (0-indexed), odd 1-indexed => even 0-indexed
		if (r % 2 == 1) rs = r - 1;
		else rs = (r == R - 1) ? R - 3 : r;
		for (int x = 0; x < rs; x += 2)
			for (int y = 0; y < C; y++) placeV(x, y);
		for (int x = rs + 3; x < R; x += 2)
			for (int y = 0; y < C; y++) placeV(x, y);
		int cs; // window left column (0-indexed), even
		if (c <= 1) cs = 0;
		else if (c >= C - 2) cs = C - 3;
		else cs = (c % 2 == 0) ? c - 2 : c - 1;
		for (int y = 0; y < cs; y += 2)
			for (int dx = 0; dx < 3; dx++) placeH(rs + dx, y);
		for (int y = cs + 3; y < C; y += 2)
			for (int dx = 0; dx < 3; dx++) placeH(rs + dx, y);
		// backtracking tile of the 3 x 3 window minus the pillar
		function<bool()> fill = [&]() -> bool {
			int fx = -1, fy = -1;
			for (int dx = 0; dx < 3 && fx < 0; dx++)
				for (int dy = 0; dy < 3; dy++)
					if (dom[rs + dx][cs + dy] == -1) { fx = rs + dx; fy = cs + dy; break; }
			if (fx < 0) return true;
			if (fy + 1 < cs + 3 && dom[fx][fy + 1] == -1) {
				dom[fx][fy] = dom[fx][fy + 1] = nextId++;
				if (fill()) return true;
				dom[fx][fy] = dom[fx][fy + 1] = -1;
				nextId--;
			}
			if (fx + 1 < rs + 3 && dom[fx + 1][fy] == -1) {
				dom[fx][fy] = dom[fx + 1][fy] = nextId++;
				if (fill()) return true;
				dom[fx][fy] = dom[fx + 1][fy] = -1;
				nextId--;
			}
			return false;
		};
		fill();
	}
	// greedy lettering
	vector<int> letter(nextId, -1);
	const int dx[4] = {-1, 1, 0, 0};
	const int dy[4] = {0, 0, -1, 1};
	for (int x = 0; x < R; x++) {
		for (int y = 0; y < C; y++) {
			int id = dom[x][y];
			if (id < 0 || letter[id] >= 0) continue;
			bool used[26] = {false};
			for (int dir = 0; dir < 4; dir++) {
				int nx = x + dx[dir], ny = y + dy[dir];
				if (nx < 0 || ny < 0 || nx >= R || ny >= C) continue;
				int nid = dom[nx][ny];
				if (nid >= 0 && nid != id && letter[nid] >= 0) used[letter[nid]] = true;
			}
			// also check neighbours reached from the domino's other cell
			for (int xx = 0; xx < R; xx++)
				for (int yy = 0; yy < C; yy++)
					if (dom[xx][yy] == id) {
						for (int dir = 0; dir < 4; dir++) {
							int nx = xx + dx[dir], ny = yy + dy[dir];
							if (nx < 0 || ny < 0 || nx >= R || ny >= C) continue;
							int nid = dom[nx][ny];
							if (nid >= 0 && nid != id && letter[nid] >= 0) used[letter[nid]] = true;
						}
					}
			int l = 0;
			while (used[l]) l++;
			letter[id] = l;
		}
	}
	for (int x = 0; x < R; x++) {
		for (int y = 0; y < C; y++) {
			if (dom[x][y] == -2) cout << '*';
			else cout << char('a' + letter[dom[x][y]]);
		}
		cout << "\n";
	}
	return 0;
}
