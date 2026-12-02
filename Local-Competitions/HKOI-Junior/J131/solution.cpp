// J131 Strategy Steps: simulate up to 100 rounds. In each round,
// players whose pick (1, 3 or 5) was chosen by nobody else move
// up by that many steps, capped at N; the game ends after the
// first round in which some player reaches the top. Output the
// number of rounds played and the final positions.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	vector<int> pos(M, 0);
	int rounds = 0;
	for (int r = 0; r < 100; r++) {
		vector<int> pick(M);
		for (int i = 0; i < M; i++) cin >> pick[i];
		rounds = r + 1;
		int cnt[6] = {0};
		for (int v : pick) cnt[v]++;
		bool ended = false;
		for (int i = 0; i < M; i++) {
			if (cnt[pick[i]] == 1) {
				pos[i] = min(N, pos[i] + pick[i]);
				if (pos[i] >= N) ended = true;
			}
		}
		if (ended) break;
	}
	cout << rounds << "\n";
	for (int i = 0; i < M; i++) {
		if (i) cout << ' ';
		cout << pos[i];
	}
	cout << "\n";
	return 0;
}
