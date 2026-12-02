// PL17F Frustrating Game
// A spell whitens exactly R red and B blue balls, and its span
// may contain no ball whitened earlier. Hence the LAST spell's
// balls are consecutive (everything else is already white),
// and reversing time the process is: repeatedly delete a
// contiguous block of exactly R reds and B blues from the
// current sequence. The counts (#red = R*S, #blue = B*S) are
// clearly necessary; they are also sufficient: in any string
// with those counts, the S disjoint consecutive blocks of
// length R + B have red counts summing to exactly R*S, so one
// of them - and hence, sliding one step at a time, some window
// - contains exactly R reds and can be deleted.
// Construction: sweep left to right with a stack; whenever the
// top R + B balls contain exactly R reds, delete them (that
// deletion is one spell, in reverse). The stack stays free of
// deletable windows, so by the argument above it ends empty
// iff the counts are proportional. The forward spell order is
// the reverse of the deletion order.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, R, B;
	if (!(cin >> N >> R >> B)) return 0;
	string s; cin >> s;
	long long reds = 0;
	for (char c : s) reds += c == 'R';
	long long blues = N - reds;
	int L = R + B;
	if (reds % R != 0 || blues % B != 0 || reds / R != blues / B) {
		cout << "NO\n";
		return 0;
	}
	struct Item { char c; int idx; int pref; }; // pref = reds up to here in stack
	vector<Item> st;
	st.reserve(N);
	vector<vector<int>> deletions;
	for (int i = 0; i < N; i++) {
		int pref = (st.empty() ? 0 : st.back().pref) + (s[i] == 'R');
		st.push_back({s[i], i + 1, pref});
		while ((int)st.size() >= L) {
			int sz = (int)st.size();
			int topReds = st.back().pref - (sz - L > 0 ? st[sz - L - 1].pref : 0);
			if (topReds != R) break;
			vector<int> spell;
			for (int j = sz - L; j < sz; j++) spell.push_back(st[j].idx);
			deletions.push_back(move(spell));
			st.resize(sz - L);
		}
	}
	if (!st.empty()) { // unreachable when counts are proportional
		cout << "NO\n";
		return 0;
	}
	cout << "YES\n" << deletions.size() << "\n";
	for (int i = (int)deletions.size() - 1; i >= 0; i--) {
		for (size_t j = 0; j < deletions[i].size(); j++) {
			if (j) cout << ' ';
			cout << deletions[i][j];
		}
		cout << "\n";
	}
	return 0;
}
