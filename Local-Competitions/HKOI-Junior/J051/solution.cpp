// J051 Pattern Matching: find the N x N window of the M x M
// scene whose pixel sum is closest to the pattern's sum
// (minimise the absolute difference); ties go to the smallest
// row, then the smallest column (1-indexed). Window sums come
// from a 2D prefix sum over the scene.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	long long psum = 0;
	for (int i = 0; i < N; i++)
		for (int j = 0; j < N; j++) {
			long long v;
			cin >> v;
			psum += v;
		}
	vector<vector<int>> pref(M + 1, vector<int>(M + 1, 0));
	for (int i = 1; i <= M; i++)
		for (int j = 1; j <= M; j++) {
			int v;
			cin >> v;
			pref[i][j] = v + pref[i - 1][j] + pref[i][j - 1] - pref[i - 1][j - 1];
		}
	long long best = LLONG_MAX;
	int br = 1, bc = 1;
	for (int r = 0; r + N <= M; r++) {
		for (int c = 0; c + N <= M; c++) {
			long long s = pref[r + N][c + N] - pref[r][c + N] - pref[r + N][c] + pref[r][c];
			long long d = llabs(s - psum);
			if (d < best) {
				best = d;
				br = r + 1;
				bc = c + 1;
			}
		}
	}
	cout << br << ' ' << bc << "\n";
	return 0;
}
