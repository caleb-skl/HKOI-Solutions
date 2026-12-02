// J022 Lovely String: a lovely string has length >= 2 and
// every adjacent pair (v1, v2) satisfies 5*v1 <= 4*v2, forcing
// strictly increasing letters. Generate all lovely strings
// ending with the given character, in lexicographic order, by
// DFS: extend the current string with the smallest possible
// next letters first, emitting whenever the target letter is
// appended.
#include <bits/stdc++.h>
using namespace std;

int target;
string cur;

void dfs(int last) {
	for (int v = last + 1; v <= target; v++) {
		if (5 * last > 4 * v) continue;
		cur.push_back(char('A' + v - 1));
		if (v == target) {
			cout << cur << "\n";
		} else {
			dfs(v);
		}
		cur.pop_back();
	}
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	char ch;
	if (!(cin >> ch)) return 0;
	target = ch - 'A' + 1;
	for (int s = 1; s < target; s++) {
		cur = string(1, char('A' + s - 1));
		dfs(s);
	}
	return 0;
}
