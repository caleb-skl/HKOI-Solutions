// S021 Amida de Go
// Part 1: sort the rungs by level b (top to bottom) and apply each
// as a swap of the tokens in adjacent columns a, a+1; output the
// final row (the starting number ending at each column).
// Part 2: realise the target permutation with adjacent swaps -
// bubble each required token left into its column - giving every
// swap its own successive level. At most n(n-1)/2 <= 4950 swaps
// (limit 10000), and distinct levels trivially satisfy the rule
// that no two rungs at one level share a vertical line.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m;
	if (!(cin >> n >> m)) return 0;
	vector<pair<int, int>> rungs; // (b, a)
	for (int i = 0; i < m; i++) {
		int a, b;
		cin >> a >> b;
		rungs.push_back({b, a});
	}
	sort(rungs.begin(), rungs.end());
	vector<int> tok(n);
	iota(tok.begin(), tok.end(), 1);
	for (auto &r : rungs) swap(tok[r.second - 1], tok[r.second]);
	for (int i = 0; i < n; i++) {
		if (i) cout << ' ';
		cout << tok[i];
	}
	cout << "\n";
	// Part 2
	int n2;
	cin >> n2;
	vector<int> target(n2);
	for (auto &x : target) cin >> x;
	vector<int> cur(n2);
	iota(cur.begin(), cur.end(), 1);
	vector<pair<int, int>> ans; // (a, b)
	int level = 0;
	for (int col = 0; col < n2; col++) {
		int pos = col;
		while (cur[pos] != target[col]) pos++;
		for (int k = pos; k > col; k--) {
			ans.push_back({k, ++level}); // swap columns k, k+1 (1-based left index k)
			swap(cur[k - 1], cur[k]);
		}
	}
	cout << ans.size() << "\n";
	for (auto &p : ans) cout << p.first << ' ' << p.second << "\n";
	return 0;
}
