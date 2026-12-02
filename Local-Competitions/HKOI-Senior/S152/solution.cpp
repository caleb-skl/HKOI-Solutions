// S152 Apple Garden
// Maximum number of trees in an M x M block of cells inside the garden:
// 2-D prefix sums over the N x N grid.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	int K; cin >> K;
	vector<vector<int>> ps(N + 1, vector<int>(N + 1, 0));
	vector<pair<int,int>> pts(K);
	for (int i = 0; i < K; i++) { cin >> pts[i].first >> pts[i].second; }
	for (auto &p : pts) ps[p.first][p.second] = 1;
	for (int i = 1; i <= N; i++)
		for (int j = 1; j <= N; j++)
			ps[i][j] += ps[i-1][j] + ps[i][j-1] - ps[i-1][j-1];
	int ans = 0;
	for (int i = 1; i + M - 1 <= N; i++)
		for (int j = 1; j + M - 1 <= N; j++) {
			int s = ps[i+M-1][j+M-1] - ps[i-1][j+M-1] - ps[i+M-1][j-1] + ps[i-1][j-1];
			ans = max(ans, s);
		}
	cout << ans << "\n";
	return 0;
}
