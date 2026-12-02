// J064 Cave Adventures: choose weapons whose covered level
// sets partition {1..N} (cover everything, overlap nothing).
// By the statement's rule, weapon k covers level k and only
// levels below k. Then the choice is forced from the top:
// level N can only be covered by weapon N; inductively, when
// levels above l are settled, any untaken weapon above l has
// its own level already covered (so it overlaps and is
// ineligible), leaving weapon l as the only candidate for an
// uncovered level l -- take it if its set is disjoint from the
// covered levels, else impossible. Should an input violate the
// label property, a general exact-cover search (Algorithm X
// with minimum-column branching) is used instead.
#include <bits/stdc++.h>
using namespace std;

int N;
vector<vector<int>> covers; // per weapon, sorted levels

// --- general exact cover fallback (Algorithm X) ---
vector<int> colRows[505];
vector<char> usedLevel;
vector<int> chosen;
bool algX(int covered) {
	if (covered == N) return true;
	// choose uncovered level with fewest available weapons
	int bestL = -1, bestCnt = INT_MAX;
	for (int l = 1; l <= N; l++) {
		if (usedLevel[l]) continue;
		int cnt = 0;
		for (int w : colRows[l]) {
			bool free = true;
			for (int x : covers[w]) if (usedLevel[x]) { free = false; break; }
			if (free) cnt++;
		}
		if (cnt == 0) return false;
		if (cnt < bestCnt) { bestCnt = cnt; bestL = l; }
	}
	for (int w : colRows[bestL]) {
		bool free = true;
		for (int x : covers[w]) if (usedLevel[x]) { free = false; break; }
		if (!free) continue;
		for (int x : covers[w]) usedLevel[x] = 1;
		chosen.push_back(w);
		if (algX(covered + (int)covers[w].size())) return true;
		chosen.pop_back();
		for (int x : covers[w]) usedLevel[x] = 0;
	}
	return false;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!(cin >> N)) return 0;
	covers.assign(N + 1, {});
	bool labelProperty = true;
	for (int k = 1; k <= N; k++) {
		int M;
		cin >> M;
		covers[k].resize(M);
		bool hasSelf = false;
		for (int i = 0; i < M; i++) {
			cin >> covers[k][i];
			if (covers[k][i] == k) hasSelf = true;
			if (covers[k][i] > k) labelProperty = false;
		}
		if (!hasSelf) labelProperty = false;
	}
	vector<int> answer;
	if (labelProperty) {
		vector<char> covered(N + 1, 0);
		bool ok = true;
		for (int l = N; l >= 1 && ok; l--) {
			if (covered[l]) continue;
			for (int x : covers[l]) if (covered[x]) { ok = false; break; }
			if (!ok) break;
			for (int x : covers[l]) covered[x] = 1;
			answer.push_back(l);
		}
		if (ok) {
			sort(answer.begin(), answer.end());
			for (int w : answer) cout << w << "\n";
			return 0;
		}
		cout << -1 << "\n";
		return 0;
	}
	// fallback
	for (int w = 1; w <= N; w++)
		for (int x : covers[w]) colRows[x].push_back(w);
	usedLevel.assign(N + 1, 0);
	if (algX(0)) {
		sort(chosen.begin(), chosen.end());
		for (int w : chosen) cout << w << "\n";
	} else {
		cout << -1 << "\n";
	}
	return 0;
}
