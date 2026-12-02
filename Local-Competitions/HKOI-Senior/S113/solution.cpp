// S113 Gravity Game
// Each push slides the man in a straight line until the next obstacle
// or the map boundary. With sorted obstacle columns per row and
// obstacle rows per column, each push is a binary search.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	long long K;
	if (!(cin >> N >> M >> K)) return 0;
	vector<string> g(N);
	for (int i = 0; i < N; i++) cin >> g[i];
	vector<vector<int>> rowObs(N), colObs(M);
	for (int i = 0; i < N; i++)
		for (int j = 0; j < M; j++)
			if (g[i][j] == '#') { rowObs[i].push_back(j); colObs[j].push_back(i); }
	int X, Y;
	cin >> X >> Y;
	--X; --Y;
	string S;
	cin >> S;
	long long total = 0;
	int r = X, c = Y;
	for (char d : S) {
		if (d == 'E') {
			auto &v = rowObs[r];
			auto it = upper_bound(v.begin(), v.end(), c);
			int stop = (it == v.end() ? M : *it) - 1;
			total += stop - c; c = stop;
		} else if (d == 'W') {
			auto &v = rowObs[r];
			auto it = lower_bound(v.begin(), v.end(), c);
			int stop = (it == v.begin() ? -1 : *prev(it)) + 1;
			total += c - stop; c = stop;
		} else if (d == 'S') {
			auto &v = colObs[c];
			auto it = upper_bound(v.begin(), v.end(), r);
			int stop = (it == v.end() ? N : *it) - 1;
			total += stop - r; r = stop;
		} else if (d == 'N') {
			auto &v = colObs[c];
			auto it = lower_bound(v.begin(), v.end(), r);
			int stop = (it == v.begin() ? -1 : *prev(it)) + 1;
			total += r - stop; r = stop;
		}
	}
	cout << total << "\n";
	return 0;
}
