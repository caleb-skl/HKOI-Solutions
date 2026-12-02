// J062 Bit Split: computer 1 starts with all N pieces valid.
// In a transfer, the destination gains piece a validly iff the
// source holds a validly at that moment; otherwise the piece is
// fake and rejected. Simulate all transfers in order and list
// the computers that end with all N valid pieces.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M, K;
	if (!(cin >> N >> M >> K)) return 0;
	vector<vector<char>> has(M + 1, vector<char>(N + 1, 0));
	for (int p = 1; p <= N; p++) has[1][p] = 1;
	for (int t = 0; t < K; t++) {
		int from, to, p;
		cin >> from >> to >> p;
		for (int i = 0; i < p; i++) {
			int a;
			cin >> a;
			if (has[from][a]) has[to][a] = 1;
		}
	}
	for (int c = 1; c <= M; c++) {
		bool full = true;
		for (int p = 1; p <= N; p++) if (!has[c][p]) full = false;
		if (full) cout << c << "\n";
	}
	return 0;
}
