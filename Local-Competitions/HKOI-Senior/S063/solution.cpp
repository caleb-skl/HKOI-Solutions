// S063 Squareland
// Label the 4-connected components of equal letters. Changing a
// cell v to a letter L merges v with the distinct adjacent
// components of letter L: alliance size = 1 + their sizes. The
// optimum is always attained by a genuine change (a cell next to
// the largest component can join it for size + 1), so scan every
// cell and every distinct neighbouring component letter.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<string> g(N);
	for (int i = 0; i < N; i++) cin >> g[i];
	vector<int> comp(N * N, -1);
	vector<int> sz;
	const int di[4] = {-1, 1, 0, 0}, dj[4] = {0, 0, -1, 1};
	for (int i = 0; i < N; i++)
		for (int j = 0; j < N; j++) {
			if (comp[i * N + j] != -1) continue;
			int cid = (int)sz.size();
			int cnt = 0;
			queue<pair<int, int>> q;
			q.push({i, j});
			comp[i * N + j] = cid;
			while (!q.empty()) {
				auto [a, b] = q.front(); q.pop();
				cnt++;
				for (int t = 0; t < 4; t++) {
					int na = a + di[t], nb = b + dj[t];
					if (na < 0 || na >= N || nb < 0 || nb >= N) continue;
					if (comp[na * N + nb] != -1 || g[na][nb] != g[i][j]) continue;
					comp[na * N + nb] = cid;
					q.push({na, nb});
				}
			}
			sz.push_back(cnt);
		}
	int best = -1, bx = 1, by = 1;
	char bc = 'A';
	for (int i = 0; i < N; i++)
		for (int j = 0; j < N; j++) {
			// try each neighbour's letter as the target letter
			for (int t = 0; t < 4; t++) {
				int ni = i + di[t], nj = j + dj[t];
				if (ni < 0 || ni >= N || nj < 0 || nj >= N) continue;
				char L = g[ni][nj];
				if (L == g[i][j]) continue;
				// sum distinct adjacent components with letter L
				int ids[4], m = 0, total = 1;
				for (int t2 = 0; t2 < 4; t2++) {
					int mi = i + di[t2], mj = j + dj[t2];
					if (mi < 0 || mi >= N || mj < 0 || mj >= N) continue;
					if (g[mi][mj] != L) continue;
					int cid = comp[mi * N + mj];
					bool dup = false;
					for (int s = 0; s < m; s++) if (ids[s] == cid) dup = true;
					if (!dup) { ids[m++] = cid; total += sz[cid]; }
				}
				if (total > best) { best = total; bx = i + 1; by = j + 1; bc = L; }
			}
		}
	cout << bx << ' ' << by << ' ' << bc << "\n" << best << "\n";
	return 0;
}
