// J253 Tournament II: reconstruct per-round speeds from records whose
// round labels were lost. A contestant's record count equals the round
// of their elimination (the champion has N - 1), so the counts must be
// exactly {1, 2, ..., N - 1, N - 1}. For each of the two candidates for
// champion, simulate forward: every other contestant reserves its
// smallest record for its own elimination round; in each round the
// eliminee plays that reserved record, and every survivor plays its
// smallest acceptable record (faster than the eliminee, or equal with a
// larger index). If a survivor has no acceptable record, the champion
// choice fails.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	int total = N * (N + 1) / 2 - 1;
	vector<vector<int>> rec(N + 1);
	for (int i = 0; i < total; i++) {
		int c, s;
		cin >> c >> s;
		rec[c].push_back(s);
	}
	vector<int> cnt(N + 1);
	for (int c = 1; c <= N; c++) cnt[c] = (int)rec[c].size();
	vector<int> sortedCnt(cnt.begin() + 1, cnt.end());
	sort(sortedCnt.begin(), sortedCnt.end());
	bool countsOk = true;
	for (int i = 0; i < N - 1; i++) if (sortedCnt[i] != i + 1) countsOk = false;
	if (sortedCnt[N - 1] != N - 1) countsOk = false;
	if (!countsOk) { cout << "oh no\n"; return 0; }
	// elimination round per contestant (by count); the two with N-1 are
	// the finalists.
	vector<int> finalists;
	for (int c = 1; c <= N; c++) if (cnt[c] == N - 1) finalists.push_back(c);

	for (int champion : finalists) {
		vector<int> elimRound(N + 1, N); // champion: N (never eliminated)
		for (int c = 1; c <= N; c++) if (c != champion) elimRound[c] = cnt[c];
		vector<int> byRound(N + 1, -1); // round -> eliminee (rounds 1..N-1)
		for (int c = 1; c <= N; c++) if (c != champion) byRound[elimRound[c]] = c;
		vector<multiset<int>> avail(N + 1);
		vector<int> reserved(N + 1, -1);
		for (int c = 1; c <= N; c++) {
			for (int s : rec[c]) avail[c].insert(s);
			if (c != champion) {
				auto it = avail[c].begin();
				reserved[c] = *it;
				avail[c].erase(it);
			}
		}
		vector<vector<int>> ans(N + 1, vector<int>(N, -1)); // [c][round]
		bool ok = true;
		for (int r = 1; r <= N - 1 && ok; r++) {
			int e = byRound[r];
			int v = reserved[e];
			ans[e][r] = v;
			for (int c = 1; c <= N; c++) {
				if (c == e || elimRound[c] < r) continue; // not alive
				// smallest acceptable: > v, or == v with c > e
				auto it = (c > e) ? avail[c].lower_bound(v) : avail[c].upper_bound(v);
				if (it == avail[c].end()) { ok = false; break; }
				ans[c][r] = *it;
				avail[c].erase(it);
			}
		}
		if (!ok) continue;
		for (int c = 1; c <= N; c++) {
			for (int r = 1; r <= N - 1; r++) {
				if (r > 1) cout << ' ';
				cout << ans[c][r];
			}
			cout << "\n";
		}
		return 0;
	}
	cout << "oh no\n";
	return 0;
}
