// S102 Igloo
// Single-elimination tournament of 2^N penguins: adjacent pairs play,
// the taller wins, ties go to the smaller contestant number (label
// order and original-number order coincide among survivors). Tux
// penguins have height 600. If at any checkpoint exactly one non-Tux
// penguin remains, it becomes champion immediately; checkpoints are
// the start and the end of each round. Otherwise the last survivor
// is champion.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	int total = 1 << N;
	vector<int> height(total);
	vector<int> orig(total);
	int pos = 0;
	for (int i = 0; i < M; i++) {
		int h, c;
		cin >> h >> c;
		for (int j = 0; j < c; j++) { height[pos] = h; orig[pos] = pos + 1; pos++; }
	}
	auto isTux = [&](int idx) { return height[idx] == 600; };
	int alive = total;
	vector<int> cur(total), nxt(total);
	iota(cur.begin(), cur.end(), 0);
	long long nonTux = 0;
	for (int i = 0; i < alive; i++) if (!isTux(cur[i])) nonTux++;
	auto checkRule = [&]() -> int { // champion's orig number if the rule fires, else -1
		if (nonTux == 1) {
			for (int i = 0; i < alive; i++) if (!isTux(cur[i])) return orig[cur[i]];
		}
		return -1;
	};
	if (int champ = checkRule(); champ != -1) { cout << champ << "\n"; return 0; }
	while (alive > 1) {
		int m = 0;
		for (int i = 0; i < alive; i += 2) {
			int a = cur[i], b = cur[i + 1];
			int win;
			if (height[a] != height[b]) win = height[a] > height[b] ? a : b;
			else win = orig[a] < orig[b] ? a : b;
			int lose = (win == a ? b : a);
			if (!isTux(lose)) nonTux--;
			nxt[m++] = win;
		}
		alive = m;
		cur.swap(nxt);
		if (int champ = checkRule(); champ != -1) { cout << champ << "\n"; return 0; }
	}
	cout << orig[cur[0]] << "\n";
	return 0;
}
