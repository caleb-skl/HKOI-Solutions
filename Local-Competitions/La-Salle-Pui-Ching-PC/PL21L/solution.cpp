// PL21L - Lockout
// Reconstruct any 4x4 grid of the 16 task IDs consistent
// with the claim sequence: after every proper prefix of
// the claims, the claiming contestant must NOT have
// completed a line (row, column, either diagonal) and
// must NOT have reached 9 claims (either would have
// ended the match early). The final claim is
// unconstrained. Claimed tasks are placed in claim
// order by backtracking: placing the t-th claim (t < N)
// is pruned exactly when it completes a line for its
// contestant or gives them 9 claims. Unclaimed tasks
// fill the remaining cells arbitrarily.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	vector<string> ids(16);
	for (int i = 0; i < 16; i++) if (!(cin >> ids[i])) return 0;
	int N;
	cin >> N;
	vector<int> claimPlayer(N);
	vector<string> claimId(N);
	for (int i = 0; i < N; i++) cin >> claimPlayer[i] >> claimId[i];
	// lines as cell index quadruples (cell = r * 4 + c)
	vector<array<int, 4>> lines;
	for (int r = 0; r < 4; r++) lines.push_back({r * 4, r * 4 + 1, r * 4 + 2, r * 4 + 3});
	for (int c = 0; c < 4; c++) lines.push_back({c, c + 4, c + 8, c + 12});
	lines.push_back({0, 5, 10, 15});
	lines.push_back({3, 6, 9, 12});
	vector<vector<int>> cellLines(16);
	for (int li = 0; li < (int)lines.size(); li++)
		for (int cell : lines[li]) cellLines[cell].push_back(li);

	vector<int> cellOf(16, -1);      // task index (in claim order / fillers) -> cell
	vector<int> taskAt(16, -1);      // cell -> sequence index
	vector<int> owner(16, 0);        // cell -> claiming player (0 if unclaimed)
	vector<int> claimCount(3, 0);
	vector<int> lineCount[3];        // per player, per line
	for (int p = 0; p < 3; p++) lineCount[p].assign(lines.size(), 0);
	mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

	function<bool(int)> dfs = [&](int t) -> bool {
		if (t == N) return true;
		int p = claimPlayer[t];
		vector<int> cells;
		for (int c = 0; c < 16; c++) if (taskAt[c] < 0) cells.push_back(c);
		shuffle(cells.begin(), cells.end(), rng);
		for (int c : cells) {
			bool bad = false;
			if (t + 1 < N) { // proper prefix: this claim must not win
				if (claimCount[p] + 1 >= 9) bad = true;
				for (int li : cellLines[c]) if (lineCount[p][li] + 1 >= 4) bad = true;
			}
			if (bad) continue;
			taskAt[c] = t;
			owner[c] = p;
			claimCount[p]++;
			for (int li : cellLines[c]) lineCount[p][li]++;
			if (dfs(t + 1)) return true;
			taskAt[c] = -1;
			owner[c] = 0;
			claimCount[p]--;
			for (int li : cellLines[c]) lineCount[p][li]--;
		}
		return false;
	};
	dfs(0);
	// (the input guarantees a grid exists)
	vector<string> grid(16);
	for (int c = 0; c < 16; c++) if (taskAt[c] >= 0) grid[c] = claimId[taskAt[c]];
	int ptr = 0;
	vector<string> rest;
	{
		set<string> claimedSet(claimId.begin(), claimId.end());
		for (auto& id : ids) if (!claimedSet.count(id)) rest.push_back(id);
	}
	for (int c = 0; c < 16; c++) if (taskAt[c] < 0) grid[c] = rest[ptr++];
	for (int r = 0; r < 4; r++) {
		for (int c = 0; c < 4; c++) {
			if (c) cout << ' ';
			cout << grid[r * 4 + c];
		}
		cout << "\n";
	}
	return 0;
}
