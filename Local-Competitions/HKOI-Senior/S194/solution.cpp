// S194 Snakes and Snakes
// Minimum moves from cell 0 to cell N, advancing 1..K per move; landing
// on a snake entry slides to its exit within the same move.
// Slides only move you backwards and cost nothing extra, so an optimal
// route never benefits from sliding: it is the minimum number of jumps
// of length <= K that land on N while never standing on an entry. The
// greedy "jump to the farthest standable cell" is optimal: by induction
// its t-th landing is at least as far as any t-jump route's. A run of
// >= K consecutive entries is an absolute barrier (every landing inside
// it slides back below it, and it is too wide to jump over).
// Implementation: sorted entries + binary search; stretches with no
// entry in the jump window are skipped arithmetically. Landing on N
// itself is the goal (checked before any snake slide).
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long N, K;
	int M;
	if (!(cin >> N >> M >> K)) return 0;
	vector<long long> entries;
	entries.reserve(M);
	unordered_set<long long> isEntry;
	isEntry.reserve(M * 2);
	for (int i = 0; i < M; i++) {
		long long a, b;
		cin >> a >> b;
		if (a < N) { // an entry at N itself: landing on N is the goal
			entries.push_back(a);
			isEntry.insert(a);
		}
	}
	sort(entries.begin(), entries.end());

	long long pos = 0, moves = 0;
	while (true) {
		if (pos + K >= N) {
			cout << moves + 1 << "\n";
			return 0;
		}
		// first entry > pos
		auto it = upper_bound(entries.begin(), entries.end(), pos);
		if (it == entries.end()) {
			// No entries left at all: straight ceiling division to N.
			long long t = (N - pos + K - 1) / K;
			cout << moves + t << "\n";
			return 0;
		}
		long long nextEntry = *it;
		if (nextEntry > pos + K) {
			// No entry in the window: jump K at a time until one enters it
			// (nextEntry - K is the first position whose window shows it).
			long long target = nextEntry - K; // smallest pos with entry in window
			long long t = (target - pos + K - 1) / K; // >= 1 jumps
			pos += t * K;
			moves += t;
			continue;
		}
		// Farthest standable cell <= pos + K: walk down over entries.
		long long land = pos + K;
		while (isEntry.count(land)) land--;
		if (land <= pos) {
			cout << "Lonely\n";
			return 0;
		}
		pos = land;
		moves++;
	}
}
