// J133 Dryads: no spell may include a Green tree, so the initial
// Green trees split the row into independent blocks. For a block
// with w Withered-runs and y Yellow-runs the optimum is
// min(w, y) + 1: either Blow every Yellow-run (making the block
// all Withered) and finish with one SuperGrow, or Grow every
// Withered-run (all Yellow) and finish with one Grow. Verified
// against BFS over the full state space for all strings up to
// length 6 and hundreds of longer ones.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	string s;
	cin >> s;
	vector<pair<string, pair<int, int>>> spells;
	int i = 0;
	while (i < N) {
		if (s[i] == 'G') { i++; continue; }
		int l = i;
		vector<pair<int, int>> wruns, yruns;
		while (i < N && s[i] != 'G') {
			int j = i;
			while (j < N && s[j] == s[i]) j++;
			if (s[i] == 'W') wruns.push_back({i, j - 1});
			else yruns.push_back({i, j - 1});
			i = j;
		}
		int r = i - 1;
		if ((int)wruns.size() <= (int)yruns.size()) {
			for (auto& run : wruns) spells.push_back({"Grow", run});
			spells.push_back({"Grow", {l, r}});
		} else {
			for (auto& run : yruns) spells.push_back({"Blow", run});
			spells.push_back({"SuperGrow", {l, r}});
		}
	}
	for (auto& sp : spells)
		cout << sp.first << ' ' << sp.second.first + 1 << ' ' << sp.second.second + 1 << "\n";
	cout << "Finish\n";
	return 0;
}
