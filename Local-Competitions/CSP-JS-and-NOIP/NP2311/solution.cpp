// NP2311 密碼鎖 (lock)
// Candidates: the 81 one-turn preimages of the first
// observed state (change one dial, or two adjacent
// dials equally, by any nonzero amount mod 10). A
// candidate password is valid iff every observed state
// differs from it by a legal turn: the difference
// vector (mod 10) has either exactly one nonzero entry,
// or exactly two adjacent equal nonzero entries.
#include <bits/stdc++.h>
using namespace std;
int main() {
	if (!freopen("lock.in", "r", stdin)) return 0;
	if (!freopen("lock.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	if (!(cin >> n)) return 0;
	vector<array<int, 5>> S(n);
	for (int i = 0; i < n; i++)
		for (int j = 0; j < 5; j++) cin >> S[i][j];
	auto legal = [&](const array<int, 5>& from, const array<int, 5>& to) {
		int d[5];
		int nz = 0, first = -1;
		for (int j = 0; j < 5; j++) {
			d[j] = (to[j] - from[j]) % 10;
			if (d[j] < 0) d[j] += 10;
			if (d[j]) { nz++; if (first < 0) first = j; }
		}
		if (nz == 1) return true;
		if (nz == 2 && first < 4 && d[first] == d[first + 1] && d[first] != 0) {
			// ensure the two nonzero entries are exactly first, first+1
			for (int j = 0; j < 5; j++) if (j != first && j != first + 1 && d[j]) return false;
			return true;
		}
		return false;
	};
	int answer = 0;
	// generate preimages of S[0]
	for (int t = 1; t <= 9; t++) {
		for (int j = 0; j < 5; j++) {
			auto P = S[0];
			P[j] = (P[j] - t + 10) % 10;
			bool ok = true;
			for (int i = 0; i < n && ok; i++) if (!legal(P, S[i])) ok = false;
			if (ok) answer++;
		}
		for (int j = 0; j < 4; j++) {
			auto P = S[0];
			P[j] = (P[j] - t + 10) % 10;
			P[j + 1] = (P[j + 1] - t + 10) % 10;
			bool ok = true;
			for (int i = 0; i < n && ok; i++) if (!legal(P, S[i])) ok = false;
			if (ok) answer++;
		}
	}
	cout << answer << "\n";
	return 0;
}
