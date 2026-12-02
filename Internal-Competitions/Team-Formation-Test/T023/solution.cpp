// T023 Game of Life II: 512x512 Life (B3/S23, dead border). Simulate
// T = 1..512 and output the most frequently occurring board (ties go to
// the earliest occurrence). NOTE: the statement says to consider
// T = 2..512, but its own sample (a single blinker, output = the
// horizontal board) only matches counting T = 1..512: over T = 2..512
// the vertical board would occur 256 times against the horizontal
// board's 255, while over T = 1..512 they tie 256-256 and the earliest
// (horizontal, T = 1) wins. This program follows the sample.
#include <bits/stdc++.h>
using namespace std;
const int N = 512;

uint64_t hashBoard(const vector<string>& g) {
	uint64_t h = 1469598103934665603ULL;
	for (auto& row : g) {
		for (char ch : row) {
			h ^= (uint64_t)(unsigned char)ch;
			h *= 1099511628211ULL;
		}
	}
	return h;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	vector<string> cur(N), nxt(N, string(N, 'O'));
	for (int i = 0; i < N; i++) if (!(cin >> cur[i])) cur[i] = string(N, 'O');
	unordered_map<uint64_t, pair<int, int>> seen; // hash -> (count, first T)
	vector<string> best = cur;
	int bestCount = 0, bestFirst = INT_MAX;
	auto consider = [&](int T) {
		uint64_t h = hashBoard(cur);
		auto& e = seen[h];
		if (e.first == 0) e = {0, T};
		e.first++;
		if (e.first > bestCount || (e.first == bestCount && e.second < bestFirst)) {
			bestCount = e.first;
			bestFirst = e.second;
			best = cur;
		}
	};
	consider(1);
	vector<int> cnt(N);
	for (int T = 2; T <= N; T++) {
		for (int i = 0; i < N; i++) {
			int up = max(i - 1, 0), dn = min(i + 1, N - 1);
			for (int j = 0; j < N; j++) {
				int lf = max(j - 1, 0), rt = min(j + 1, N - 1);
				int c = 0;
				for (int ii = up; ii <= dn; ii++)
					for (int jj = lf; jj <= rt; jj++)
						if ((ii != i || jj != j) && cur[ii][jj] == 'X') c++;
				bool alive = cur[i][j] == 'X';
				nxt[i][j] = (c == 3 || (alive && c == 2)) ? 'X' : 'O';
			}
		}
		cur.swap(nxt);
		consider(T);
	}
	for (auto& row : best) cout << row << "\n";
	return 0;
}
