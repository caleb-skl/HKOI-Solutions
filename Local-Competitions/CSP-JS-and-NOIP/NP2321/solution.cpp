// NP2321 詞典 (dict)
// For word i to become the unique minimum, choose its
// permutation s and, independently, a permutation of
// every other word larger than s. Word j can be made
// larger than s iff maxPerm(w_j) > s, so with
// M_i = min over j != i of maxPerm(w_j) the best choice
// is s = minPerm(w_i): feasible iff minPerm(w_i) < M_i.
#include <bits/stdc++.h>
using namespace std;
int main() {
	if (!freopen("dict.in", "r", stdin)) return 0;
	if (!freopen("dict.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m;
	if (!(cin >> n >> m)) return 0;
	vector<string> mn(n), mx(n);
	string w;
	for (int i = 0; i < n; i++) {
		cin >> w;
		int cnt[26] = {};
		for (char ch : w) cnt[ch - 'a']++;
		string lo, hi;
		lo.reserve(m); hi.reserve(m);
		for (int c = 0; c < 26; c++) lo.append(cnt[c], char('a' + c));
		for (int c = 25; c >= 0; c--) hi.append(cnt[c], char('a' + c));
		mn[i] = lo; mx[i] = hi;
	}
	string answer(n, '0');
	if (n == 1) { cout << "1\n"; return 0; }
	// smallest and second smallest maxPerm
	int i1 = 0, i2 = -1;
	for (int i = 1; i < n; i++) if (mx[i] < mx[i1]) { i2 = i1; i1 = i; }
	for (int i = 0; i < n; i++) {
		if (i == i1) continue;
		if (i2 < 0 || mx[i] < mx[i2]) i2 = i;
	}
	for (int i = 0; i < n; i++) {
		const string& bound = (i == i1) ? mx[i2] : mx[i1];
		if (mn[i] < bound) answer[i] = '1';
	}
	cout << answer << "\n";
	return 0;
}
