// NP2411 決鬥 (duel)
// A kill assignment is a matching (each monster attacks
// at most once, each victim dies once) with r_attacker >
// r_victim; it decomposes into chains of strictly
// increasing r, which can always be ordered in time
// (each chain's kills from the smallest victim upward),
// and any game gives such a matching. So max kills =
// maximum bipartite matching for the threshold relation.
// Greedy: victims in increasing r, each takes the
// smallest still-unused attacker with r > r_victim.
#include <bits/stdc++.h>
using namespace std;
int main() {
	if (!freopen("duel.in", "r", stdin)) return 0;
	if (!freopen("duel.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	if (!(cin >> n)) return 0;
	vector<int> r(n);
	for (int i = 0; i < n; i++) cin >> r[i];
	sort(r.begin(), r.end());
	multiset<int> attackers(r.begin(), r.end());
	long long kills = 0;
	for (int v : r) {
		auto it = attackers.upper_bound(v);
		if (it != attackers.end()) {
			attackers.erase(it);
			kills++;
		}
	}
	cout << (n - kills) << "\n";
	return 0;
}
