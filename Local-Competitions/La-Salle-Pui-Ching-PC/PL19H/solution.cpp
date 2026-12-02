// PL19H - Hacking
// Maximum bipartite matching between 3 hackers and 3
// websites, where hacker i can take website j iff
// skill_i > difficulty_j. Greedy: process websites from
// easiest to hardest, assigning the weakest hacker who is
// still strong enough (standard exchange argument).
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	vector<long long> d(3), s(3);
	for (int i = 0; i < 3; i++) if (!(cin >> d[i])) return 0;
	for (int i = 0; i < 3; i++) if (!(cin >> s[i])) return 0;
	sort(d.begin(), d.end());
	sort(s.begin(), s.end());
	int ans = 0, j = 0;
	for (int i = 0; i < 3; i++) {
		while (j < 3 && s[j] <= d[i]) j++;
		if (j == 3) break;
		ans++;
		j++;
	}
	cout << ans << "\n";
	return 0;
}
