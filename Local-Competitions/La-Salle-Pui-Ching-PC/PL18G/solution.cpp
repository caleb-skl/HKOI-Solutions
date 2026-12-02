// PL18G Go
// The white stones are forced: every neighbour cell of
// a black stone must be occupied, and a white stone
// must touch a black stone, so the white set is exactly
// the vertex boundary of the black set. Black stones
// cannot sit on the board edge (they need 4 neighbours).
// The task is therefore: place M interior cells whose
// vertex boundary has size exactly N, or report
// Impossible (N > 4M, or N below the minimum boundary
// BMIN[M]; the table was computed offline — every value
// is achieved by the constructor, and the values are
// confirmed minimal by integer programming for small M
// and by exhaustive failure of the search below them).
// Construction: greedy growth that adds the cell whose
// boundary change best matches the required average,
// then exact local repair by single relocations, then
// seeded random-restart hill climbing.
#include <bits/stdc++.h>
using namespace std;
const int B = 19;
const int BMIN[81] = {0,
4,6,7,8,8,9,10,10,11,11,
12,12,12,13,13,14,14,14,15,15,
15,16,16,16,16,17,17,17,18,18,
18,18,19,19,19,19,20,20,20,20,
20,21,21,21,21,22,22,22,22,22,
23,23,23,23,23,24,24,24,24,24,
24,25,25,25,25,25,26,26,26,26,
26,26,27,27,27,27,27,27,28,28};
int N, M;
bool inside(int r, int c) { return r >= 1 && r < B - 1 && c >= 1 && c < B - 1; }
const int DR[4] = {-1, 1, 0, 0}, DC[4] = {0, 0, -1, 1};

struct State {
	bool black[B][B] = {};
	int cover[B][B] = {}; // number of black neighbours
	int boundary = 0;
	void add(int r, int c) {
		if (cover[r][c] > 0) boundary--; // c itself leaves the boundary
		black[r][c] = true;
		for (int d = 0; d < 4; d++) {
			int nr = r + DR[d], nc = c + DC[d];
			if (nr < 0 || nr >= B || nc < 0 || nc >= B) continue;
			if (++cover[nr][nc] == 1 && !black[nr][nc]) boundary++;
		}
	}
	void remove(int r, int c) {
		black[r][c] = false;
		for (int d = 0; d < 4; d++) {
			int nr = r + DR[d], nc = c + DC[d];
			if (nr < 0 || nr >= B || nc < 0 || nc >= B) continue;
			if (--cover[nr][nc] == 0 && !black[nr][nc]) boundary--;
		}
		if (cover[r][c] > 0) boundary++; // c becomes a boundary cell
	}
	int deltaAdd(int r, int c) const {
		int delta = (cover[r][c] > 0) ? -1 : 0;
		for (int d = 0; d < 4; d++) {
			int nr = r + DR[d], nc = c + DC[d];
			if (nr < 0 || nr >= B || nc < 0 || nc >= B) continue;
			if (cover[nr][nc] == 0 && !black[nr][nc]) delta++;
		}
		return delta;
	}
};

bool construct(State& st) {
	// greedy growth
	st.add(B / 2, B / 2);
	int placed = 1;
	while (placed < M) {
		double want = double(N - st.boundary) / (M - placed);
		int bestDelta = INT_MAX, br = -1, bc = -1;
		double bestScore = 1e100;
		for (int r = 1; r < B - 1; r++) for (int c = 1; c < B - 1; c++) {
			if (st.black[r][c]) continue;
			int d = st.deltaAdd(r, c);
			double score = fabs(d - want) + 0.001 * (abs(r - B / 2) + abs(c - B / 2));
			if (score < bestScore) { bestScore = score; bestDelta = d; br = r; bc = c; }
		}
		st.add(br, bc);
		placed++;
	}
	if (st.boundary == N) return true;
	// local repair: single relocations
	for (int pass = 0; pass < 60 && st.boundary != N; pass++) {
		int curErr = abs(st.boundary - N);
		int bestErr = curErr, fr = -1, fc = -1, tr = -1, tc = -1;
		vector<pair<int,int>> blacks, empties;
		for (int r = 1; r < B - 1; r++) for (int c = 1; c < B - 1; c++)
			(st.black[r][c] ? blacks : empties).push_back({r, c});
		for (auto [r1, c1] : blacks) {
			st.remove(r1, c1);
			for (auto [r2, c2] : empties) {
				int nb = st.boundary + st.deltaAdd(r2, c2);
				int err = abs(nb - N);
				if (err < bestErr) { bestErr = err; fr = r1; fc = c1; tr = r2; tc = c2; }
			}
			st.add(r1, c1);
		}
		if (bestErr >= curErr) break;
		st.remove(fr, fc);
		st.add(tr, tc);
	}
	return st.boundary == N;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!(cin >> N >> M)) return 0;
	if (N > 4 * M || N < BMIN[M]) {
		cout << "Impossible\n";
		return 0;
	}
	State st;
	if (!construct(st)) {
		// seeded hill-climbing restarts
		mt19937 rng(1234567 + N * 1000 + M);
		for (int restart = 0; restart < 40 && st.boundary != N; restart++) {
			State cur;
			vector<pair<int,int>> cells;
			for (int r = 1; r < B - 1; r++) for (int c = 1; c < B - 1; c++) cells.push_back({r, c});
			shuffle(cells.begin(), cells.end(), rng);
			for (int i = 0; i < M; i++) cur.add(cells[i].first, cells[i].second);
			for (int it = 0; it < 20000 && cur.boundary != N; it++) {
				int r1 = 1 + rng() % (B - 2), c1 = 1 + rng() % (B - 2);
				int r2 = 1 + rng() % (B - 2), c2 = 1 + rng() % (B - 2);
				if (!cur.black[r1][c1] || cur.black[r2][c2]) continue;
				int before = abs(cur.boundary - N);
				cur.remove(r1, c1);
				cur.add(r2, c2);
				int after = abs(cur.boundary - N);
				if (after > before && rng() % 100 < 92) { cur.remove(r2, c2); cur.add(r1, c1); }
			}
			if (cur.boundary == N) { st = cur; break; }
		}
	}
	if (st.boundary != N) {
		cout << "Impossible\n";
		return 0;
	}
	for (int r = 0; r < B; r++) {
		for (int c = 0; c < B; c++) {
			if (st.black[r][c]) cout << 'x';
			else if (st.cover[r][c] > 0) cout << 'o';
			else cout << '.';
		}
		cout << "\n";
	}
	return 0;
}
