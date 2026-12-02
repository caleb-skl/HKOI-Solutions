// S123 Songs
// Find the smallest x >= 0 such that every song note shifted by x is
// playable. The smallest song note must land on a playable note, so
// the only candidates are x = p_j - song[0] >= 0, tried in increasing
// order; each is checked against a hash set of playable notes.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int A, B;
	long long N;
	if (!(cin >> A >> B >> N)) return 0;
	vector<long long> song(A);
	for (auto &v : song) cin >> v;
	vector<long long> play(B);
	for (auto &v : play) cin >> v;
	unordered_set<long long> playable(play.begin(), play.end());
	for (int j = 0; j < B; j++) {
		long long x = play[j] - song[0];
		if (x < 0) continue;
		bool ok = true;
		for (long long a : song) if (!playable.count(a + x)) { ok = false; break; }
		if (ok) { cout << x << "\n"; return 0; }
	}
	cout << "Impossible\n";
	return 0;
}
