// G275 Riddler
// Hamiltonian path on the 2 x N ladder starting at clue 1's cell
// (r, c), visiting the clues in ascending order. Structure of any
// such path (by the first step from the start cell):
//  - Stepping into one side block forces that block to be a
//    detour - entered at (r, c-1) and left at (other, c-1) - and
//    that traversal is the UNIQUE snake (cut parity: every cut
//    inside the block is crossed exactly twice, once per row).
//    The path then steps to (other, c) and finishes with a tail
//    traversal of the remaining strip, which is contiguous.
//  - A vertical first step strands a side block unless that side
//    is empty, so the two patterns (detour left / detour right,
//    either possibly empty) cover everything.
// The tail (a ladder strip with the start cell removed, entered
// at (other, c)) has a richer family than the two plain snakes -
// e.g. the zipper that crosses at every column - so it is found
// by an iterative DFS with clue-order, degree and barrier
// pruning. The statement guarantees a valid path exists.
#include <bits/stdc++.h>
using namespace std;

int N, C;
vector<pair<int, int>> cluePos;
vector<vector<int>> clueAt;

// Iterative DFS over the tail strip.
struct TailDFS {
	vector<vector<char>> inStrip, vis;
	vector<int> colUnvis;          // unvisited strip cells per column
	set<int> colsWithUnvis;        // columns containing unvisited strip cells
	set<int> fullCols;             // strip columns with no unvisited cells
	vector<pair<int, int>> path;
	int total = 0;
	int nextClue = 1;
	static constexpr int dr[4] = {-1, 1, 0, 0};
	static constexpr int dc[4] = {0, 0, -1, 1};

	int degUnvis(int r, int c) const {
		int d = 0;
		for (int t = 0; t < 4; t++) {
			int ni = r + dr[t], nj = c + dc[t];
			if (ni < 0 || ni > 1 || nj < 0 || nj >= N) continue;
			if (inStrip[ni][nj] && !vis[ni][nj]) d++;
		}
		return d;
	}
	void markVis(int r, int c, bool v) {
		vis[r][c] = v;
		if (inStrip[r][c]) {
			colUnvis[c] += v ? -1 : 1;
			if (colUnvis[c] == 0) { colsWithUnvis.erase(c); fullCols.insert(c); }
			else { colsWithUnvis.insert(c); fullCols.erase(c); }
		}
	}
	void initCols() {
		colUnvis.assign(N, 0);
		for (int i = 0; i < 2; i++)
			for (int j = 0; j < N; j++)
				if (inStrip[i][j]) colUnvis[j]++;
		for (int j = 0; j < N; j++)
			if (colUnvis[j] > 0) colsWithUnvis.insert(j);
	}
	// Sound pruning after the head moved to (r, c): returns false
	// if the branch is certainly dead.
	bool alive(int r, int c) const {
		int remaining = total - (int)path.size();
		if (remaining == 0) return true;
		// degree prune around the head: an unvisited neighbour of
		// the head with no unvisited neighbours is unreachable
		// unless it is the last cell; also count such "leaf" cells
		// near the head - at most one cell in the whole strip may
		// be forced to be the path end.
		for (int t = 0; t < 4; t++) {
			int ni = r + dr[t], nj = c + dc[t];
			if (ni < 0 || ni > 1 || nj < 0 || nj >= N) continue;
			if (!inStrip[ni][nj] || vis[ni][nj]) continue;
			if (degUnvis(ni, nj) == 0 && remaining > 1) return false;
		}
		// barrier prune: a fully visited strip column strictly
		// between the head and an unvisited cell cuts that cell off
		if (!colsWithUnvis.empty()) {
			int L = *colsWithUnvis.begin(), R = *colsWithUnvis.rbegin();
			if (L < c) {
				auto it = fullCols.upper_bound(L);
				if (it != fullCols.end() && *it < c) return false;
			}
			if (R > c) {
				auto it = fullCols.lower_bound(c + 1);
				if (it != fullCols.end() && *it < R) return false;
			}
		}
		return true;
	}
	struct Frame { int r, c, nextDir, savedNext; };
	bool run(int er, int ec) {
		if (total == 0) return true;
		vector<Frame> st;
		// enter the entry cell
		{
			int ci = clueAt[er][ec];
			if (ci != 0 && ci != nextClue) return false;
			markVis(er, ec, true);
			path.push_back({er, ec});
			int saved = nextClue;
			if (ci != 0) nextClue++;
			st.push_back({er, ec, 0, saved});
			if ((int)path.size() == total) return true;
		}
		while (!st.empty()) {
			Frame &f = st.back();
			if (f.nextDir == 0 && (int)path.size() < total && !alive(f.r, f.c)) {
				// dead on arrival: undo this frame
				markVis(f.r, f.c, false);
				path.pop_back();
				nextClue = f.savedNext;
				st.pop_back();
				continue;
			}
			bool advanced = false;
			while (f.nextDir < 4) {
				int t = f.nextDir++;
				int ni = f.r + dr[t], nj = f.c + dc[t];
				if (ni < 0 || ni > 1 || nj < 0 || nj >= N) continue;
				if (!inStrip[ni][nj] || vis[ni][nj]) continue;
				int ci = clueAt[ni][nj];
				if (ci != 0 && ci != nextClue) continue;
				int saved = nextClue;
				markVis(ni, nj, true);
				path.push_back({ni, nj});
				if (ci != 0) nextClue++;
				st.push_back({ni, nj, 0, saved});
				advanced = true;
				break;
			}
			if (advanced) {
				if ((int)path.size() == total) return true;
				continue;
			}
			// exhausted: undo this frame
			markVis(f.r, f.c, false);
			path.pop_back();
			nextClue = f.savedNext;
			st.pop_back();
		}
		return false;
	}
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!(cin >> N >> C)) return 0;
	cluePos.assign(C + 1, {});
	clueAt.assign(2, vector<int>(N, 0));
	for (int i = 1; i <= C; i++) {
		int x, y;
		cin >> x >> y;
		--x; --y;
		cluePos[i] = {x, y};
		clueAt[x][y] = i;
	}
	int sr = cluePos[1].first, sc = cluePos[1].second;
	int other = 1 - sr;

	vector<pair<int, int>> answer;
	bool solved = false;
	for (int pattern = 0; pattern < 2 && !solved; pattern++) {
		vector<pair<int, int>> path;
		path.push_back({sr, sc});
		int nextClue = 2;
		bool bad = false;
		if (pattern == 0) { // detour into columns [0, sc)
			for (int j = sc - 1; j >= 0 && !bad; j--) {
				int ci = clueAt[sr][j];
				if (ci != 0) { if (ci != nextClue) bad = true; else nextClue++; }
				path.push_back({sr, j});
			}
			for (int j = 0; j < sc && !bad; j++) {
				int ci = clueAt[other][j];
				if (ci != 0) { if (ci != nextClue) bad = true; else nextClue++; }
				path.push_back({other, j});
			}
		} else { // detour into columns (sc, N)
			for (int j = sc + 1; j < N && !bad; j++) {
				int ci = clueAt[sr][j];
				if (ci != 0) { if (ci != nextClue) bad = true; else nextClue++; }
				path.push_back({sr, j});
			}
			for (int j = N - 1; j > sc && !bad; j--) {
				int ci = clueAt[other][j];
				if (ci != 0) { if (ci != nextClue) bad = true; else nextClue++; }
				path.push_back({other, j});
			}
		}
		if (bad) continue;
		TailDFS td;
		td.inStrip.assign(2, vector<char>(N, 0));
		td.vis.assign(2, vector<char>(N, 0));
		int lo = (pattern == 0 ? sc : 0), hi = (pattern == 0 ? N - 1 : sc);
		for (int i = 0; i < 2; i++)
			for (int j = lo; j <= hi; j++) td.inStrip[i][j] = 1;
		td.inStrip[sr][sc] = 0;
		td.total = 0;
		for (int i = 0; i < 2; i++)
			for (int j = 0; j < N; j++) td.total += td.inStrip[i][j];
		td.nextClue = nextClue;
		td.initCols();
		if (td.run(other, sc)) {
			path.insert(path.end(), td.path.begin(), td.path.end());
			if ((int)path.size() == 2 * N) {
				answer = path;
				solved = true;
			}
		}
	}
	vector<vector<int>> step(2, vector<int>(N, 0));
	for (int i = 0; i < (int)answer.size(); i++)
		step[answer[i].first][answer[i].second] = i + 1;
	for (int r = 0; r < 2; r++) {
		for (int j = 0; j < N; j++) {
			if (j) cout << ' ';
			cout << step[r][j];
		}
		cout << "\n";
	}
	return 0;
}
