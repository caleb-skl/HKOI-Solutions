// NP2401 撲克牌 (poker)
// Answer = 52 - number of distinct cards held.
#include <bits/stdc++.h>
using namespace std;
int main() {
	if (!freopen("poker.in", "r", stdin)) return 0;
	if (!freopen("poker.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	if (!(cin >> n)) return 0;
	set<string> seen;
	for (int i = 0; i < n; i++) {
		string s; cin >> s;
		seen.insert(s);
	}
	cout << (52 - (int)seen.size()) << "\n";
	return 0;
}
