// NP2402 地圖探險 (explore)
// Direct simulation: k <= 1e6 steps per case, O(1) per step.
#include <bits/stdc++.h>
using namespace std;
int main() {
	if (!freopen("explore.in", "r", stdin)) return 0;
	if (!freopen("explore.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int T;
	if (!(cin >> T)) return 0;
	const int dx[4] = {0, 1, 0, -1};
	const int dy[4] = {1, 0, -1, 0};
	while (T--) {
		int n, m, k;
		cin >> n >> m >> k;
		int x, y, d;
		cin >> x >> y >> d;
		--x; --y;
		vector<string> g(n);
		for (int i = 0; i < n; i++) cin >> g[i];
		vector<char> vis((size_t)n * m, 0);
		vis[(size_t)x * m + y] = 1;
		long long cnt = 1;
		for (int step = 0; step < k; step++) {
			int nx = x + dx[d], ny = y + dy[d];
			if (nx >= 0 && nx < n && ny >= 0 && ny < m && g[nx][ny] == '.') {
				x = nx; y = ny;
				if (!vis[(size_t)x * m + y]) {
					vis[(size_t)x * m + y] = 1;
					cnt++;
				}
			} else {
				d = (d + 1) & 3;
			}
		}
		cout << cnt << "\n";
	}
	return 0;
}
