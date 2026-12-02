// J043 Reversi: for each vacant square, place a White piece
// and, in each of the 8 directions, count the Black pieces
// lying between the new piece and a White piece with only
// Black pieces in between. Output the maximum total over all
// vacant squares (0 if no move captures anything).
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	vector<string> b(8);
	for (int i = 0; i < 8; i++) if (!(cin >> b[i])) return 0;
	const int dr[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
	const int dc[8] = {-1, 0, 1, -1, 1, -1, 0, 1};
	int best = 0;
	for (int r = 0; r < 8; r++) {
		for (int c = 0; c < 8; c++) {
			if (b[r][c] != '.') continue;
			int total = 0;
			for (int d = 0; d < 8; d++) {
				int cnt = 0;
				int nr = r + dr[d], nc = c + dc[d];
				while (nr >= 0 && nr < 8 && nc >= 0 && nc < 8 && b[nr][nc] == 'B') {
					cnt++;
					nr += dr[d];
					nc += dc[d];
				}
				if (cnt > 0 && nr >= 0 && nr < 8 && nc >= 0 && nc < 8 && b[nr][nc] == 'W')
					total += cnt;
			}
			best = max(best, total);
		}
	}
	cout << best << "\n";
	return 0;
}
